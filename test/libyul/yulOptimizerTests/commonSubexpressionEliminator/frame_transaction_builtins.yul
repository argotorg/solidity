// The frame transaction builtins can halt execution and are therefore not movable.
{
    let a := txparam(2)
    let b := txparam(2)
    let c := framedataload(0, 1)
    let d := framedataload(0, 1)
    let e := hasclaim(a, c, 0)
    let f := hasclaim(a, c, 0)
    sstore(0, add(add(b, d), add(e, f)))
}
// ====
// EVMVersion: >=@future
// ----
// step: commonSubexpressionEliminator
//
// {
//     let a := txparam(2)
//     let b := txparam(2)
//     let c := framedataload(0, 1)
//     let d := framedataload(0, 1)
//     let e := hasclaim(a, c, 0)
//     let f := hasclaim(a, c, 0)
//     sstore(0, add(add(b, d), add(e, f)))
// }
