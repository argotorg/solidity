{
    mstore(0, 7)
    let a := mload(0)
    framedatacopy(0, 0, 32, 0)
    let b := mload(0)
    eventdatacopy(0, 0, 0, 32)
    let c := mload(0)
    sstore(0, add(a, add(b, c)))
}
// ====
// EVMVersion: >=@future
// ----
// step: loadResolver
//
// {
//     {
//         let _1 := 7
//         let _2 := 0
//         mstore(_2, _1)
//         let a := _1
//         let _5 := 32
//         framedatacopy(_2, _2, _5, _2)
//         let b := mload(_2)
//         eventdatacopy(_2, _2, _2, _5)
//         sstore(_2, add(a, add(b, mload(_2))))
//     }
// }
