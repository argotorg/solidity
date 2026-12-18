contract C {
    function f() public view {
        assembly { approve(0, 0, 3) }
    }
    function g() public pure {
        assembly { approve(0, 0, 3) }
    }
}
// ====
// EVMVersion: >=@future
// ----
// TypeError 8961: (63-79): Function cannot be declared as view because this expression (potentially) modifies the state.
// TypeError 8961: (138-154): Function cannot be declared as pure because this expression (potentially) modifies the state.
