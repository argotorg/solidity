contract C {
    function f() public view {
        tx.payer;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 9582: (52-60): Member "payer" not found or not visible after argument-dependent lookup in tx.
