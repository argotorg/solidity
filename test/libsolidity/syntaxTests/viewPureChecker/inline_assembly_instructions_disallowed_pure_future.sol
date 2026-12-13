contract C {
    function f() public pure {
        assembly {
            pop(txtrace(0, 0))
            eventdatacopy(0, 0, 0, 0)
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
// TypeError 2527: (79-92): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (106-131): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
