{
    let _0 := 0
    let _32 := 32
    let _3 := 3
    let _42 := 42

    mstore(_0, _42) // Used. APPROVE returns the memory region.
    approve(_0, _32, _3)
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
//         let _3 := 3
//         mstore(_0, 42)
//         approve(_0, _32, _3)
//     }
// }
