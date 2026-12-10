{
    mstore(0, 7)
    let a := mload(0)
    framedatacopy(0, 0, 32, 0)
    let b := mload(0)
    sstore(0, add(a, b))
}
// ====
// EVMVersion: >=bogota
// ----
// step: loadResolver
//
// {
//     {
//         let _1 := 7
//         let _2 := 0
//         mstore(_2, _1)
//         let a := _1
//         framedatacopy(_2, _2, 32, _2)
//         sstore(_2, add(a, mload(_2)))
//     }
// }
