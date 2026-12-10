{
    let _slot := 0
    let _one := 1
    let _two := 2
    let _three := 3
    sstore(_slot, _one)
    pop(framedataload(_slot, _slot))
    pop(hasclaim(_one, _two, _three))
    sstore(_slot, _two)
    approve(_slot, _slot, _three)
}
// ====
// EVMVersion: >=bogota
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let _slot := 0
//         let _one := 1
//         let _two := 2
//         let _three := 3
//         pop(framedataload(_slot, _slot))
//         pop(hasclaim(_one, _two, _three))
//         sstore(_slot, _two)
//         approve(_slot, _slot, _three)
//     }
// }
