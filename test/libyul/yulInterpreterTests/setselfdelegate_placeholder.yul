{
    sstore(7, 1)
    setselfdelegate(0x1234)
    sstore(8, 2)
}
// ====
// EVMVersion: >=bogota
// ----
// Trace:
//   SETSELFDELEGATE(4660)
// Memory dump:
// Storage dump:
//   0000000000000000000000000000000000000000000000000000000000000007: 0000000000000000000000000000000000000000000000000000000000000001
// Transient storage dump:
