contract C {
    function f() public view {
        uint256 txtype = tx.txtype;
        uint256 nonce = tx.nonce;
        address sender = tx.sender;
        uint256 maxPriorityFee = tx.maxpriorityfee;
        uint256 maxFee = tx.maxfee;
        uint256 blobCount = tx.blobcount;
        bytes32 sigHash = tx.sighash;
        uint256 frameCount = tx.framecount;
        uint256 frameIndex = tx.frameindex;
        uint256 stateGasLeft = tx.stategasleft;

        // `sender` is also a member of `msg`; the two are different values.
        address caller = msg.sender;
        txtype; nonce; sender; maxPriorityFee; maxFee; blobCount; sigHash; frameCount; frameIndex; stateGasLeft; caller;
    }
}
// ====
// EVMVersion: >=bogota
// ----
