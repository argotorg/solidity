// The frame transaction builtins halt outside of a frame transaction or on invalid arguments.
// Unused calls are not removed.
{
    let a := txparam(2)
    let b := frameparam(1, 0)
    let c := framedataload(0, 1)
    let d := hasclaim(0, 0, 0)
}
// ====
// EVMVersion: >=@future
// ----
// step: unusedPruner
//
// {
//     {
//         pop(txparam(2))
//         pop(frameparam(1, 0))
//         pop(framedataload(0, 1))
//         pop(hasclaim(0, 0, 0))
//     }
// }
