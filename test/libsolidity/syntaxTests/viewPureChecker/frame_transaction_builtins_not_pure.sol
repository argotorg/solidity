contract C {
    function f() public pure {
        assembly {
            pop(txparam(2))
            pop(frameparam(1, 0))
            pop(framedataload(0, 1))
            framedatacopy(0, 0, 32, 1)
            pop(hasclaim(0, 0, 0))
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
// TypeError 2527: (79-89): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (107-123): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (141-160): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (174-200): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (217-234): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
