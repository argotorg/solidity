// x is declared as arg but reassigned to add(arg, 32), so the two sstores write different slots
// and neither may be removed. x is not tracked because it is reassigned.
{
    function f(arg)
    {
        let x := arg
        x := add(arg, 32)
        sstore(x, 0xAA)
        sstore(arg, 0xBB)
    }
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     function f(arg)
//     {
//         let x := arg
//         x := add(arg, 32)
//         sstore(x, 0xAA)
//         sstore(arg, 0xBB)
//     }
// }
