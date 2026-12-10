{
    // The copies can halt, so they are kept even though the memory is never read.
    let _0 := 0
    let _32 := 32
    framedatacopy(_0, _0, _32, _0)
    eventdatacopy(_0, _0, _0, _32)
    sstore(0, 1)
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
//         framedatacopy(_0, _0, _32, _0)
//         eventdatacopy(_0, _0, _0, _32)
//         sstore(0, 1)
//     }
// }
