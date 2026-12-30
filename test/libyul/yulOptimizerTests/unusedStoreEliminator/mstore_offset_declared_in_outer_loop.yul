// The offset of mstore(a, ...) in the inner loop is declared in the body of the outer loop,
// so it differs between iterations of the outer loop. The next iteration of the outer loop reads
// the word written in the previous one through b, so the mstore must be kept.
// The store is still active when the inner loop ends and it is the back edge of the outer loop
// that has to mark it as used.
{
    let ptr := calldataload(0)
    let r := 0
    for { let i := 0 } lt(i, 3) { i := add(i, 1) } {
        let b := ptr
        r := add(r, mload(b))
        let a := add(ptr, 0x20)
        for { let j := 0 } lt(j, 2) { j := add(j, 1) } {
            mstore(a, add(i, j))
        }
        ptr := add(ptr, 0x20)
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
//         let i := 0
//         let i_11 := i
//         for { }
//         lt(i, 3)
//         {
//             let r_23 := r
//             let i_24 := i
//             let ptr_25 := ptr
//             i := add(i_24, 1)
//             let i_12 := i
//         }
//         {
//             let r_17 := r
//             let i_18 := i
//             let ptr_19 := ptr
//             r := add(r_17, mload(ptr_19))
//             let r_13 := r
//             let a := add(ptr_19, 0x20)
//             let j := 0
//             let j_14 := j
//             for { }
//             lt(j, 2)
//             {
//                 let j_21 := j
//                 j := add(j_21, 1)
//                 let j_15 := j
//             }
//             { mstore(a, add(i_18, j)) }
//             let j_22 := j
//             ptr := add(ptr_19, 0x20)
//             let ptr_16 := ptr
//         }
//         let r_26 := r
//         let i_27 := i
//         let ptr_28 := ptr
//         sstore(0, r_26)
//     }
// }
