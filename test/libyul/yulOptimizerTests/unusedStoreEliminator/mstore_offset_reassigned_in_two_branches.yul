// From a bug report: `a` is derived from `v` between two branches that both reassign `v`.
// When both branches are taken, `v` equals `a` at the mstore, so mload(a) reads the stored value
// and the mstore must not be removed.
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
// step: unusedStoreEliminator
//
// {
//     {
//         let v := calldataload(0xff)
//         let v_11 := v
//         switch calldataload(0)
//         case 0 {
//             v := add(v_11, 0x20)
//             let v_12 := v
//         }
//         let v_14 := v
//         let a := add(v_14, 0x20)
//         switch calldataload(0)
//         case 0 {
//             v := add(v_14, 0x20)
//             let v_13 := v
//         }
//         let v_15 := v
//         mstore(v_15, 7)
//         sstore(0, mload(a))
//     }
// }
