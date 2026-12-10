contract C {
    function f() external {
        tx.approve();
    }
}
// ====
// EVMVersion: <bogota
// ----
// TypeError 5214: (49-59): "approve" is not supported by the VM version.
