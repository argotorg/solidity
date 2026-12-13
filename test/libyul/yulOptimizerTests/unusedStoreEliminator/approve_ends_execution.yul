{
    // The store is unused: APPROVE ends the frame and returns only the first byte of memory.
    let _0 := 0
    let _1 := 1
    let _3 := 3
    let _32 := 32
    let _42 := 42

    mstore(_32, _42)
    approve(_0, _1, _3)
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
//         let _3 := 3
//         let _32 := 32
//         let _42 := 42
//         approve(_0, _1, _3)
//     }
// }
