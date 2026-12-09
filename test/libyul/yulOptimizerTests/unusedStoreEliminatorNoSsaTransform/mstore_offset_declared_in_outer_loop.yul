// The offset of mstore(a, v) in the inner loop is declared in the body of the outer loop,
// so it differs between iterations of the outer loop. The next iteration of the outer loop reads
// the word written in the previous one through b, so the mstore must be kept.
// The store is still active when the inner loop ends and it is the back edge of the outer loop
// that has to mark it as used.
// The pointer is kept in storage, so that the offsets do not reference reassigned variables,
// and the stored value is a variable, so that the mstore is a candidate for removal.
{
    let r := 0
    for { let i := 0 } lt(i, 3) { i := add(i, 1) } {
        let p := sload(0)
        let b := p
        r := add(r, mload(b))
        let a := add(p, 0x20)
        for { let j := 0 } lt(j, 2) { j := add(j, 1) } {
            let v := add(i, j)
            mstore(a, v)
        }
        sstore(0, a)
    }
    sstore(1, r)
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let r := 0
//     let i := 0
//     for { } lt(i, 3) { i := add(i, 1) }
//     {
//         let p := sload(0)
//         let b := p
//         r := add(r, mload(b))
//         let a := add(p, 0x20)
//         let j := 0
//         for { } lt(j, 2) { j := add(j, 1) }
//         {
//             let v := add(i, j)
//             mstore(a, v)
//         }
//         sstore(0, a)
//     }
//     sstore(1, r)
// }
