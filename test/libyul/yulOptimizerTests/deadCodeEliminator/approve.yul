{
    approve(0, 0, 3)
    sstore(0, 1)
}
// ====
// EVMVersion: >=@future
// ----
// step: deadCodeEliminator
//
// { approve(0, 0, 3) }
