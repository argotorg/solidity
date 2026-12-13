{
    let count := txtrace(0x11, 0)
    eventdatacopy(0, 0, 0, 32)
    sstore(0, add(count, mload(0)))
}
// ====
// EVMVersion: >=@future
// ----
