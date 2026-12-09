// arg is reassigned, so the offset of mstore(arg, 0xAA) is not tracked and the store is kept,
// although it does not overlap the returned area [b, b + 32). This is a lost optimization.
{
    function f(arg)
    {
        let b := arg
        arg := add(arg, 32)
        let outLen := 32
        mstore(arg, 0xAA)
        return(b, outLen)
    }
}

// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     function f(arg)
//     {
//         let b := arg
//         arg := add(arg, 32)
//         let outLen := 32
//         mstore(arg, 0xAA)
//         return(b, outLen)
//     }
// }
