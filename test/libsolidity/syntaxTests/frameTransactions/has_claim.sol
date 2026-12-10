contract C {
    address constant VERIFIER = address(0x81a3);

    function f(bytes32 key) public view returns (bool) {
        bool a = tx.hasclaim(VERIFIER, key, tx.sighash);
        bool b = tx.hasclaim(address(this), bytes32(0), bytes32(uint256(1)));
        return a && b;
    }
}
// ====
// EVMVersion: >=bogota
// ----
