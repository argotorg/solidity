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
// step: unusedStoreEliminator
//
// {
//     {
//         let i := 0
//         let i_9 := i
//         for { }
//         lt(i, 2)
//         {
//             let i_12 := i
//             i := add(i_12, 1)
//             let i_10 := i
//         }
//         {
//             let s := i
//             sstore(s, 0)
//             mstore(0, sload(0))
//             sstore(s, 1)
//         }
//         let i_13 := i
//         revert(0, 32)
//     }
// }
