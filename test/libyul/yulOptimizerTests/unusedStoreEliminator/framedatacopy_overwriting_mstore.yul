{
    let _0 := 0
    let _32 := 32
    let _42 := 42

    mstore(_0, _42) // Redundant. FRAMEDATACOPY overwrites it.
    framedatacopy(_0, _0, _32, _0)

    return(0, 0x20)
}
// ====
// EVMVersion: >=bogota
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let _0 := 0
//         let _32 := 32
//         let _42 := 42
//         framedatacopy(_0, _0, _32, _0)
//         return(0, 0x20)
//     }
// }
