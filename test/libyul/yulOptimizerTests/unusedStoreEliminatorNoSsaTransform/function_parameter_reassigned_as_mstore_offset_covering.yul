// arg is reassigned, so the offset of mstore(arg, 0xAA) is not tracked and the store is kept.
// This is correct here: the store overlaps the returned area [b, b + 32).
{
    function f(arg)
    {
        let b := arg
        arg := add(arg, 1)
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
//         arg := add(arg, 1)
//         let outLen := 32
//         mstore(arg, 0xAA)
//         return(b, outLen)
//     }
// }
