{
    let v := 32
    if and(calldataload(0), 1) {
        v := 32
    }
    let a := v
    v := 0
    if and(calldataload(0), 1) {
        v := 32
    }
    mstore(add(v, 32), 7)
    sstore(0x8, mload(a))
}
// ----
// step: fullSuite
//
// {
//     {
//         let v := 32
//         let _1 := and(calldataload(0), 1)
//         if _1 { v := v }
//         let a := v
//         v := 0
//         if _1 { v := 32 }
//         mstore(add(v, 32), 7)
//         sstore(0x8, mload(a))
//     }
// }
