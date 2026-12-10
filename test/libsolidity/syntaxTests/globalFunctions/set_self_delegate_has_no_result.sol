contract C {
    function f(address delegate) public returns (bool) {
        bool changed = setselfdelegate(delegate);
        return changed;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 7364: (78-118): Different number of components on the left hand side (1) than on the right hand side (0).
