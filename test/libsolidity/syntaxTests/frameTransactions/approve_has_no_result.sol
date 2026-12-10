contract C {
    function f() public returns (bool) {
        bool done = tx.approve(1);
        return done;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 7364: (62-87): Different number of components on the left hand side (1) than on the right hand side (0).
