// From a bug report: `a` is derived from `v` between two branches that both reassign `v`.
// When both branches are taken, `v` equals `a` at the mstore, so mload(a) reads the stored value
// and the mstore must not be removed.
// Without the SSA transform, v is not tracked because it is reassigned, so the mstore is kept
// regardless of how a relates to v.
{
    let v := calldataload(0xff)
    switch calldataload(0)
    case 0 {
        v := add(v, 0x20)
    }
    let a1 := add(v, 0x20)
    let a := a1
    switch calldataload(0)
    case 0 {
        v := add(v, 0x20)
    }
    let y := 7
    mstore(v, y)
    sstore(0, mload(a))
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let v := calldataload(0xff)
//     switch calldataload(0)
//     case 0 { v := add(v, 0x20) }
//     let a1 := add(v, 0x20)
//     let a := a1
//     switch calldataload(0)
//     case 0 { v := add(v, 0x20) }
//     let y := 7
//     mstore(v, y)
//     sstore(0, mload(a))
// }
