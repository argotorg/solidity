contract C {
    uint256 constant BALANCE_CHANGES = tx.balancechanges;
}
// ====
// EVMVersion: >=@future
// ----
// TypeError 8349: (52-69): Initial value for constant variable has to be runtime constant.
