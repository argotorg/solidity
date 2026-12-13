{
    let _zero := 0
    let _stateGas := 0x0b
    let _one := 1
    let _two := 2
    // Creating slot 0 spends state gas in this frame.
    sstore(_zero, _one)
    let left := txparam(_stateGas)
    sstore(_zero, _two)
    // Clearing a slot created by frame 0 refunds state gas to that frame.
    sstore(_one, _zero)
    let used := frameparam(_zero, _stateGas)
    sstore(_one, _two)
    mstore(_zero, add(left, used))
    return(_zero, 32)
}
// ====
// EVMVersion: >=bogota
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         let _zero := 0
//         let _stateGas := 0x0b
//         let _one := 1
//         let _two := 2
//         sstore(_zero, _one)
//         let left := txparam(_stateGas)
//         sstore(_zero, _two)
//         sstore(_one, _zero)
//         let used := frameparam(_zero, _stateGas)
//         sstore(_one, _two)
//         mstore(_zero, add(left, used))
//         return(_zero, 32)
//     }
// }
