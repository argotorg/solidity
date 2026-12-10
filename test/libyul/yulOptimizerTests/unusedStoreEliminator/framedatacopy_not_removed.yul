{
    // The copy can halt, so it is kept even though the memory is never read.
    let _0 := 0
    let _32 := 32
    framedatacopy(_0, _0, _32, _0)
    sstore(0, 1)
}
// ====
// EVMVersion: >=bogota
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let _0 := 0
//         framedatacopy(_0, _0, 32, _0)
//         sstore(0, 1)
//     }
// }
