contract C {
    function a(address delegate) public view {
        setselfdelegate(delegate);
    }
    function b(address delegate) public pure {
        setselfdelegate(delegate);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 8961: (68-93): Function cannot be declared as view because this expression (potentially) modifies the state.
// TypeError 8961: (156-181): Function cannot be declared as pure because this expression (potentially) modifies the state.
