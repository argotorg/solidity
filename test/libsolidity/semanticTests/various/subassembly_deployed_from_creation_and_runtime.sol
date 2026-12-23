// D deploys C both from its constructor and from its runtime code. The creation code of C then has to be
// available both in the creation code of D and in its runtime code, which is a part of the creation code.
// It is included in the bytecode only once and the creation code of D refers to the copy in its runtime code.
// Test additionally refers to the runtime code of C.
contract C {
    function get() public pure returns (uint256) {
        return 42;
    }
}

contract D {
    C public c;
    constructor() {
        c = new C();
    }
    function deploy() public returns (uint256) {
        return new C().get();
    }
}

contract Test {
    function test() public returns (uint256, uint256, bool) {
        D d = new D();
        return (d.c().get(), d.deploy(), address(d.c()).codehash == keccak256(type(C).runtimeCode));
    }
}
// ----
// test() -> 42, 42, true
// gas irOptimized: 143290
// gas irOptimized code: 92600
// gas legacy: 145918
// gas legacy code: 198200
// gas legacyOptimized: 143444
// gas legacyOptimized code: 102400
// gas ssaCFGOptimized: 143003
// gas ssaCFGOptimized code: 80200
