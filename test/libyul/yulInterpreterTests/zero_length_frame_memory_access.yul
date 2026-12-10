{
    framedatacopy(42, 1, 0, 2)
    eventdatacopy(3, 43, 1, 0)
    approve(44, 0, 1)
}
// ====
// EVMVersion: >=@future
// simplifyExpressions: true
// ----
// Trace:
//   FRAMEDATACOPY(0, 1, 0, 2)
//   EVENTDATACOPY(3, 0, 1, 0)
//   APPROVE(0, 0, 1)
// Memory dump:
// Storage dump:
// Transient storage dump:
