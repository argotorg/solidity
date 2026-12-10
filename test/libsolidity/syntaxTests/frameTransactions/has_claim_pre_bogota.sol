contract C {
    function f(bytes32 key) public view returns (bool) {
        return tx.hasclaim(address(1), key, key);
    }
}
// ====
// EVMVersion: <bogota
// ----
// TypeError 5214: (85-96): "hasclaim" is not supported by the VM version.
