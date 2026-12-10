{
    let _0 := 0
    let _32 := 32
    let _42 := 42

    mstore(_0, _42) // Redundant. EVENTDATACOPY overwrites it.
    eventdatacopy(_0, _0, _0, _32)

    return(0, 0x20)
}
// ====
// EVMVersion: >=@future
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let _0 := 0
//         let _32 := 32
//         let _42 := 42
//         eventdatacopy(_0, _0, _0, _32)
//         return(0, 0x20)
//     }
// }
