// mstore(a, ...) must NOT be eliminated: it is read back via b one iteration later.
// Same as mstore_loop_carried_dependency.yul, but the loop is nested at depth 6.
// At this depth UnusedStoreBase does not visit the loop body a second time,
// but marks all stores that are active after the first visit as used.
{
    let ptr := calldataload(0)
    let r := 0
    for { } calldataload(0x20) { } {
        for { } calldataload(0x40) { } {
            for { } calldataload(0x60) { } {
                for { } calldataload(0x80) { } {
                    for { } calldataload(0xa0) { } {
                        for { let i := 0 } lt(i, 3) { i := add(i, 1) } {
                            let b := ptr // reads word written by previous iteration
                            r := add(r, mload(b))
                            let a := add(ptr, 0x20) // writes word read by next iteration
                            mstore(a, add(i, 1))
                            ptr := add(ptr, 0x20)
                        }
                    }
                }
            }
        }
    }
    sstore(0, r)
}
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let ptr := calldataload(0)
//         let ptr_9 := ptr
//         let r := 0
//         let r_10 := r
//         for { } calldataload(0x20) { }
//         {
//             let r_15 := r
//             let ptr_16 := ptr
//             for { } calldataload(0x40) { }
//             {
//                 let r_17 := r
//                 let ptr_18 := ptr
//                 for { } calldataload(0x60) { }
//                 {
//                     let r_19 := r
//                     let ptr_20 := ptr
//                     for { } calldataload(0x80) { }
//                     {
//                         let r_21 := r
//                         let ptr_22 := ptr
//                         for { } calldataload(0xa0) { }
//                         {
//                             let r_23 := r
//                             let ptr_24 := ptr
//                             let i := 0
//                             let i_11 := i
//                             for { }
//                             lt(i, 3)
//                             {
//                                 let r_28 := r
//                                 let i_29 := i
//                                 let ptr_30 := ptr
//                                 i := add(i_29, 1)
//                                 let i_12 := i
//                             }
//                             {
//                                 let r_25 := r
//                                 let i_26 := i
//                                 let ptr_27 := ptr
//                                 r := add(r_25, mload(ptr_27))
//                                 let r_13 := r
//                                 let a := add(ptr_27, 0x20)
//                                 mstore(a, add(i_26, 1))
//                                 ptr := add(ptr_27, 0x20)
//                                 let ptr_14 := ptr
//                             }
//                         }
//                     }
//                 }
//             }
//         }
//         let r_31 := r
//         let ptr_32 := ptr
//         sstore(0, r_31)
//     }
// }
