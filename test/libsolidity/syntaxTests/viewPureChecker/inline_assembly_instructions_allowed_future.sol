contract C {
    function f() public {
        assembly {
            pop(txtrace(0, 0))
            eventdatacopy(0, 0, 0, 0)
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
// Warning 2018: (17-142): Function state mutability can be restricted to view
