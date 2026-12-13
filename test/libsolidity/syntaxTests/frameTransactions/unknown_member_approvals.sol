contract C {
    function f() public view {
        tx.approvals(1);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 9582: (52-64): Member "approvals" not found or not visible after argument-dependent lookup in tx.
