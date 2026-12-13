{
    framedatacopy(42, 1, 0, 2)
    eventdatacopy(3, 43, 1, 0)
    approve(44, 0, 1)
}
// ====
// EVMVersion: >=@future
// ----
// step: expressionSimplifier
//
// {
//     {
//         let _1 := 2
//         let _2 := 0
//         let _3 := 1
//         framedatacopy(0, _3, _2, _1)
//         eventdatacopy(3, 0, _3, _2)
//         approve(0, _2, _3)
//     }
// }
