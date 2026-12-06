{
    let x := calldataload(0)
    x := calldataload(32) // Reassignment; a and b both refer to the new value
    let a := add(x, 32)
    let b := x
    let outLen := 32
    // Unused, no overlap with [b, b+outLen]. Still kept: a and b refer to the reassigned x,
    // so their values are treated as unknown.
    mstore(a, 0xAA)
    return(b, outLen)
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let x := calldataload(0)
//     x := calldataload(32)
//     let a := add(x, 32)
//     let b := x
//     let outLen := 32
//     mstore(a, 0xAA)
//     return(b, outLen)
// }
