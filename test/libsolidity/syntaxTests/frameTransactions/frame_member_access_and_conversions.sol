contract C {
    function f(uint8 index, address payable verifier, bytes32 key) external view {
        (tx.framemode)(0);
        (tx).txtype;
        tx.framemode;
        tx.framedataword(index, index);
        tx.hasclaim(verifier, key, tx.sighash);
    }
}
// ====
// EVMVersion: >=bogota
// ----
