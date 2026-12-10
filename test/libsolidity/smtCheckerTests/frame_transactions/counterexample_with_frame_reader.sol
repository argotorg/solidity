contract C {
    function checkFrame(uint256 index) external view {
        require(tx.framecount == 1);
        assert(tx.framemode(index) == 0);
    }
}
// ====
// EVMVersion: >=bogota
// SMTEngine: chc
// SMTTargets: assert
// SMTIgnoreCex: no
// ----
// Warning 6328: (113-145): CHC: Assertion violation happens here.\nCounterexample:\n\nindex = 0\n\nTransaction trace:\nC.constructor()\nC.checkFrame(0){ tx.framecount: 1 }
