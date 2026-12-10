contract C {
    function f(uint256 i) public view {
        address target = tx.frametarget(i);
        uint256 gasLimit = tx.framegaslimit(i);
        uint256 mode = tx.framemode(i);
        uint256 flags = tx.frameflags(i);
        uint256 dataLength = tx.framedatalength(i);
        uint256 status = tx.framestatus(i);
        uint256 scope = tx.framescope(i);
        bool atomic = tx.frameatomic(i);
        uint256 value = tx.framevalue(i);
        uint256 stateGasLimit = tx.framestategaslimit(i);
        uint256 gasUsed = tx.framegasused(i);
        uint256 stateGasUsed = tx.framestategasused(i);
        // Any expression of a type convertible to uint256 is an index.
        uint8 small = 1;
        tx.framemode(small);
        tx.framemode(tx.frameindex + 1);
        tx.framemode(2);
        target; gasLimit; mode; flags; dataLength; status; scope; atomic; value; stateGasLimit; gasUsed; stateGasUsed;
    }
}
// ====
// EVMVersion: >=bogota
// ----
