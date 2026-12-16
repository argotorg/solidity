contract C {
    uint public i;
    constructor(uint newI) {
        i = newI;
    }
}
contract D {
    C c;
    constructor(uint v) {
        c = new C(v);
    }
    function f() public returns (uint r) {
        return c.i();
    }
}
// ====
// targetContract: D
// ----
// constructor(): 2 ->
// gas irOptimized: 138573
// gas irOptimized code: 49400
// gas legacy: 145569
// gas legacy code: 95600
// gas legacyOptimized: 138297
// gas legacyOptimized code: 54600
// gas ssaCFGOptimized: 137767
// gas ssaCFGOptimized code: 42200
// f() -> 2
