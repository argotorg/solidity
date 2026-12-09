// mstore(a, v) must NOT be eliminated: it is read back via b one iteration later.
// The loop is nested at depth 6. At this depth UnusedStoreBase does not visit the loop body
// a second time, but marks all stores that are active after the first visit as used.
// The pointer is kept in storage, so that the offsets do not reference reassigned variables,
// and the stored value is a variable, so that the mstore is a candidate for removal.
{
    let r := 0
    for { } calldataload(0x20) { } {
        for { } calldataload(0x40) { } {
            for { } calldataload(0x60) { } {
                for { } calldataload(0x80) { } {
                    for { } calldataload(0xa0) { } {
                        for { let i := 0 } lt(i, 3) { i := add(i, 1) } {
                            let p := sload(0)
                            let b := p // reads word written by previous iteration
                            r := add(r, mload(b))
                            let a := add(p, 0x20) // writes word read by next iteration
                            let v := add(i, 1)
                            mstore(a, v)
                            sstore(0, a)
                        }
                    }
                }
            }
        }
    }
    sstore(1, r)
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let r := 0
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
//                         let i := 0
//                         for { } lt(i, 3) { i := add(i, 1) }
//                         {
//                             let p := sload(0)
//                             let b := p
//                             r := add(r, mload(b))
//                             let a := add(p, 0x20)
//                             let v := add(i, 1)
//                             mstore(a, v)
//                             sstore(0, a)
//                         }
//                     }
//                 }
//             }
//         }
//     }
//     sstore(1, r)
// }
