contract C {
    function values() public view returns (uint256) {
        return tx.txtype + tx.nonce + uint160(tx.sender) + tx.maxpriorityfee + tx.maxfee + tx.blobcount +
            uint256(tx.sighash) + tx.framecount + tx.frameindex + tx.stategasleft;
    }
    function fields(uint256 i) public view returns (uint256) {
        return uint160(tx.frametarget(i)) + tx.framemode(i) + tx.framescope(i) + (tx.frameatomic(i) ? 1 : 0);
    }
    function data(uint256 i) public view returns (uint256) {
        return uint256(tx.framedataword(i, 0)) + tx.framedata(i).length;
    }
    function claim(bytes32 key) public view returns (bool) {
        return tx.hasclaim(address(1), key, tx.sighash);
    }
}
// ====
// EVMVersion: >=bogota
// ----
