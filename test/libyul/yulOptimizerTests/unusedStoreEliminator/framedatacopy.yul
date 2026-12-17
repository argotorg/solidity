// Memory written by `framedatacopy()` cannot be reasoned about, since the instruction
// halts when the frame index is out of bounds. It is never removed.
{
    framedatacopy(0, 0, 32, 1)
    mstore(0, 1)
    sstore(0, mload(0))
}
// ====
// EVMVersion: >=@future
// ----
// step: unusedStoreEliminator
//
// {
//     {
//         framedatacopy(0, 0, 32, 1)
//         mstore(0, 1)
//         sstore(0, mload(0))
//     }
// }
