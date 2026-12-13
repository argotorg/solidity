contract C {
    function f(address delegate) public {
        setselfdelegate(delegate);
    }
}
// ====
// EVMVersion: <bogota
// ----
// DeclarationError 7576: (63-78): Undeclared identifier.
