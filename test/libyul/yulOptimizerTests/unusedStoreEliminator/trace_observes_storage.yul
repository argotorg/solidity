{
    let _slot := 0
    let _slotBefore := 8
    let _before := 1
    let _after := 2
    sstore(_slot, _before)
    let observed := txtrace(_slotBefore, _slot)
    sstore(_slot, _after)
    mstore(_slot, observed)
    return(_slot, 32)
}
// ====
// EVMVersion: >=@future
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let _slot := 0
//         let _slotBefore := 8
//         let _before := 1
//         let _after := 2
//         sstore(_slot, _before)
//         let observed := txtrace(_slotBefore, _slot)
//         sstore(_slot, _after)
//         mstore(_slot, observed)
//         return(_slot, 32)
//     }
// }
