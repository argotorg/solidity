contract C {
    function f() public {
        tx.approve({scope: 1});
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 9582: (47-57): Member "approve" not found or not visible after argument-dependent lookup in tx.
