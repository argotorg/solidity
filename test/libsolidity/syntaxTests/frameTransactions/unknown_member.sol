contract C {
    function f() public view {
        tx.framemodes(0);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 9582: (52-65): Member "framemodes" not found or not visible after argument-dependent lookup in tx.
