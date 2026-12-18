// `approve()` terminates successfully like `return()`: the storage write is kept,
// the memory it returns is kept, and the unrelated memory write is removed.
{
    sstore(0, 1)
    mstore(0, 2)
    mstore(64, 3)
    approve(0, 32, 3)
}
// ====
// EVMVersion: >=@future
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         sstore(0, 1)
//         mstore(0, 2)
//         let _5 := 3
//         let _6 := 64
//         approve(0, 32, 3)
//     }
// }
