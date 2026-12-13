contract C {
    function f() public view {
        assembly {
            approve(0, 0, 1)
        }
    }
    function g() public view {
        assembly {
            setselfdelegate(1)
        }
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 8961: (75-91): Function cannot be declared as view because this expression (potentially) modifies the state.
// TypeError 8961: (170-188): Function cannot be declared as view because this expression (potentially) modifies the state.
