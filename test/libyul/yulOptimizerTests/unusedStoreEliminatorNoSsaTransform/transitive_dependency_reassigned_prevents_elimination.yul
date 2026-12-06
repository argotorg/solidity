{
    let x := calldataload(0)
    let y := add(x, 32) // Transitively depends on x
    let b := x
    x := calldataload(32) // Reassignment; y and b keep referring to the old value of x
    let a := y
    let outLen := 32
    // Unused, no overlap with [b, b+outLen]. Still kept: y and b refer to the reassigned x,
    // so their values (and the value of a) are treated as unknown.
    mstore(a, 0xAA)
    return(b, outLen)
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let x := calldataload(0)
//     let y := add(x, 32)
//     let b := x
//     x := calldataload(32)
//     let a := y
//     let outLen := 32
//     mstore(a, 0xAA)
//     return(b, outLen)
// }
