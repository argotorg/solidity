{
    let mode := frameparam(txparam(0x0a), 0x02)
    sstore(0, framedataload(0, 0))
    framedatacopy(0, 0, 32, 0)
    sstore(1, hasclaim(0x81a1, 1, txparam(0x08)))
    if mode { approve(0, 32, 3) }
}
// ====
// EVMVersion: >=bogota
// ----
