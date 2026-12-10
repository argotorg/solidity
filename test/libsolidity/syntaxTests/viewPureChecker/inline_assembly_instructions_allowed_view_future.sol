contract C {
    function f() public view {
        assembly {
            pop(txtrace(0, 0))
            eventdatacopy(0, 0, 0, 0)
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
