contract C {
    function f() public view returns (bytes32 ret) {
        assembly {
            // EIP-4844 specifies that if `index >= len(tx.blob_versioned_hashes)`, `blobhash(index)` should return 0.
            // Thus, as the transaction has only two blob hashes,
            // the return value of the function below MUST be zero.
            ret := blobhash(2)
        }
    }
}
// ====
// EVMVersion: >=cancun
// ----
// f() -> 0x00
