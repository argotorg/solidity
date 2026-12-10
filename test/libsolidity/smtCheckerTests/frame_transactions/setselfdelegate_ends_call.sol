contract C {
    uint value;
    uint zeroWrite;
    function delegateIndirectly(address next) external {
        value = 1;
        migrate(next);
        assert(false);
    }
    function migrate(address next) internal {
        setselfdelegate(next);
    }
    function delegateDirectly(address next) external {
        setselfdelegate(next);
        assert(false);
    }
    function delegateToZero() external {
        zeroWrite = 1;
        setselfdelegate(address(0));
    }
    function checkValue() external view {
        assert(value == 0);
    }
    function checkZeroWrite() external view {
        assert(zeroWrite == 0);
    }
}
// ====
// EVMVersion: >=bogota
// SMTEngine: chc
// SMTTargets: assert
// SMTIgnoreCex: no
// ----
// Warning 5740: (156-169): Unreachable code.
// Warning 5740: (354-367): Unreachable code.
// Warning 4588: (231-252): Assertion checker does not yet implement this type of function call.
// Warning 4588: (323-344): Assertion checker does not yet implement this type of function call.
// Warning 4588: (447-474): Assertion checker does not yet implement this type of function call.
// Warning 6328: (532-550): CHC: Assertion violation happens here.\nCounterexample:\nvalue = 1, zeroWrite = 0\n\nTransaction trace:\nC.constructor()\nState: value = 0, zeroWrite = 0\nC.delegateIndirectly(0x01)\n    C.migrate(0x01) -- internal call\nState: value = 1, zeroWrite = 0\nC.checkValue()
// Info 1391: CHC: 3 verification condition(s) proved safe! Enable the model checker option "show proved safe" to see all of them.
