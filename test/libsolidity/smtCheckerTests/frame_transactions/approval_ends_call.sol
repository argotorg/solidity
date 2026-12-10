contract C {
    uint value;
    function approveIndirectly() external {
        value = 1;
        approve();
        assert(false);
    }
    function approve() internal {
        tx.approve(2);
    }
    function approveDirectly() external {
        tx.approve(2, "");
        assert(false);
    }
    function checkValue() external view {
        assert(value == 0);
    }
}
// ====
// EVMVersion: >=bogota
// SMTEngine: chc
// SMTTargets: assert
// SMTIgnoreCex: no
// ----
// Warning 5740: (119-132): Unreachable code.
// Warning 5740: (280-293): Unreachable code.
// Warning 6328: (351-369): CHC: Assertion violation happens here.\nCounterexample:\nvalue = 1\n\nTransaction trace:\nC.constructor()\nState: value = 0\nC.approveIndirectly()\n    C.approve() -- internal call\nState: value = 1\nC.checkValue()
// Info 1391: CHC: 2 verification condition(s) proved safe! Enable the model checker option "show proved safe" to see all of them.
