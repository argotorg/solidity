// The mstore in the innermost loop is overwritten by its next iteration or by mstore(p, 2)
// after the loop, so it can be removed. The innermost loop is nested at depth 6.
// At this depth UnusedStoreBase does not visit the loop body a second time,
// but marks all stores that are active after the first visit as used.
// So the mstore is kept, even though it is not used.
{
    let p := calldataload(0)
    for { } calldataload(0x20) { } {
        for { } calldataload(0x40) { } {
            for { } calldataload(0x60) { } {
                for { } calldataload(0x80) { } {
                    for { } calldataload(0xa0) { } {
                        for { } calldataload(0xc0) { } {
                            let v := calldataload(0xe0)
                            mstore(p, v)
                        }
                        mstore(p, 2)
                    }
                }
            }
        }
    }
    return(p, 0x20)
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let p := calldataload(0)
//     for { } calldataload(0x20) { }
//     {
//         for { } calldataload(0x40) { }
//         {
//             for { } calldataload(0x60) { }
//             {
//                 for { } calldataload(0x80) { }
//                 {
//                     for { } calldataload(0xa0) { }
//                     {
//                         for { } calldataload(0xc0) { }
//                         {
//                             let v := calldataload(0xe0)
//                             mstore(p, v)
//                         }
//                         mstore(p, 2)
//                     }
//                 }
//             }
//         }
//     }
//     return(p, 0x20)
// }
