contract C {
    function f(address delegate) public {
        assembly {
            setselfdelegate(delegate)
        }
    }
}
// ====
// EVMVersion: >=bogota
// ----
