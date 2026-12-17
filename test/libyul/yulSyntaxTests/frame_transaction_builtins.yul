{
    let sender := txparam(2)
    let mode := frameparam(1, 0)
    let word := framedataload(0, 1)
    framedatacopy(0, 0, 32, 1)
    if hasclaim(sender, mload(0), word) { approve(0, 0, 3) }
    pop(mode)
}
// ====
// EVMVersion: >=@future
// ----
