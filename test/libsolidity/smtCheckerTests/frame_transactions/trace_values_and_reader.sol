contract C {
    function checkTrace(uint256 index) external view {
        require(tx.eventcount == 1);
        assert(tx.eventtopiccount(index) == 0);
    }
}
// ====
// EVMVersion: >=@future
// SMTEngine: chc
// SMTTargets: assert
// SMTIgnoreCex: no
// ----
// Warning 6328: (113-151): CHC: Assertion violation happens here.\nCounterexample:\n\nindex = 0\n\nTransaction trace:\nC.constructor()\nC.checkTrace(0){ tx.eventcount: 1 }
