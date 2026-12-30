{
    let i := 0
    for { } lt(i, 2) { i := add(i, 1) }
    {
        // s is declared in the loop body, so it has a different value in each iteration.
        // sstore(s, 1) is not overwritten by sstore(s, 0) of the next iteration,
        // and sload(0) of the next iteration reads it, so it must not be removed.
        let s := i
        sstore(s, 0)
        mstore(0, sload(0))
        sstore(s, 1)
    }
    revert(0, 32)
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let i := 0
//     for { } lt(i, 2) { i := add(i, 1) }
//     {
//         let s := i
//         sstore(s, 0)
//         mstore(0, sload(0))
//         sstore(s, 1)
//     }
//     revert(0, 32)
// }
