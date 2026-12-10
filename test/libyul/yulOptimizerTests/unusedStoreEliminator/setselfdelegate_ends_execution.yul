{
    // The memory store is unused because SETSELFDELEGATE ends the frame with empty return data.
    // The storage store must be kept because SETSELFDELEGATE can end the frame cleanly.
    let _0 := 0
    let _1 := 1
    let _42 := 42

    mstore(_0, _42)
    sstore(_0, _1)
    setselfdelegate(_1)
}
// ====
// EVMVersion: >=bogota
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let _0 := 0
//         let _1 := 1
//         let _42 := 42
//         sstore(_0, _1)
//         setselfdelegate(_1)
//     }
// }
