{
    let x := 1000
    let i := 0
    // mstore(x, 7) in iteration k is read by mload in iteration k + 5,
    // so it must not be removed.
    // x is reassigned, so the offset of mstore(x, 7) is not tracked and the store is kept
    // regardless of the analysis.
    for { } lt(i, 6) { mstore(x, 7) i := add(i, 1) } {
        sstore(i, mload(add(x, 256)))
        x := sub(x, 64)
    }
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let x := 1000
//     let i := 0
//     for { }
//     lt(i, 6)
//     {
//         mstore(x, 7)
//         i := add(i, 1)
//     }
//     {
//         sstore(i, mload(add(x, 256)))
//         x := sub(x, 64)
//     }
// }
