contract C {
    function a() public {
        tx.approve(3);
        tx.approve(2, "data");
    }
}
// ====
// EVMVersion: <bogota
// ----
// TypeError 5214: (47-57): "approve" is not supported by the VM version.
// TypeError 5214: (70-80): "approve" is not supported by the VM version.
