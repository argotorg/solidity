// From a bug report: `a` is a copy of `v` taken between two branches that both reassign `v`.
// When the condition holds, `b` equals `a` at the mstore, so mload(a) reads the stored value
// and the mstore must not be removed.
{
    let v := 32
    if true {
        if and(calldataload(0), 1) {
            v := 32
        }
    }
    let a1 := v
    let a := a1
    if true {
        v := 0
        if and(calldataload(0), 1) {
            v := 32
        }
    }
    let b := add(v, 32)
    let newValue := 7
    mstore(b, newValue)
    let result := mload(a)
    sstore(0x8, result)
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let v := 32
//     if true
//     {
//         if and(calldataload(0), 1) { v := 32 }
//     }
//     let a1 := v
//     let a := a1
//     if true
//     {
//         v := 0
//         if and(calldataload(0), 1) { v := 32 }
//     }
//     let b := add(v, 32)
//     let newValue := 7
//     mstore(b, newValue)
//     let result := mload(a)
//     sstore(0x8, result)
// }
