// The length of calldatacopy(p, 0, len) is a variable declared in the loop, so it can differ
// between iterations. The calldatacopy(p, 0x100, len) of the next iteration has the same start
// and the same length variable, but it does not cover the previous calldatacopy(p, 0, len)
// if len is smaller in that iteration. The second iteration returns the area written by the
// first one, so the store must be kept.
{
    let p := calldataload(0)
    for { let i := 0 } 1 { i := add(i, 0x20) } {
        let len := calldataload(i)
        calldatacopy(p, 0x100, len)
        if eq(i, 0x20) { return(p, 0x40) }
        calldatacopy(p, 0, len)
    }
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let p := calldataload(0)
//     let i := 0
//     for { } 1 { i := add(i, 0x20) }
//     {
//         let len := calldataload(i)
//         calldatacopy(p, 0x100, len)
//         if eq(i, 0x20) { return(p, 0x40) }
//         calldatacopy(p, 0, len)
//     }
// }
