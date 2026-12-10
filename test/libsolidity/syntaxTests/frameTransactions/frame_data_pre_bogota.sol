contract C {
    function f(uint256 i) public view {
        tx.framedataword(i, 0);
        tx.framedata(i);
    }
}
// ====
// EVMVersion: <bogota
// ----
// TypeError 5214: (61-77): "framedataword" is not supported by the VM version.
// TypeError 5214: (93-105): "framedata" is not supported by the VM version.
