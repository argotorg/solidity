contract C {
    function a() public view {
        tx.approve(3);
    }
    function b() public pure {
        tx.approve(3);
    }
    function c() public view {
        tx.approve(3, "data");
    }
    function d() public {
        tx.approve(3);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 8961: (52-65): Function cannot be declared as view because this expression (potentially) modifies the state.
// TypeError 8961: (112-125): Function cannot be declared as pure because this expression (potentially) modifies the state.
// TypeError 8961: (172-193): Function cannot be declared as view because this expression (potentially) modifies the state.
