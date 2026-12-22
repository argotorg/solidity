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
// ----
// constructor(): 2 ->
// gas irOptimized: 138609
// gas irOptimized code: 49400
// gas legacy: 145633
// gas legacy code: 95600
// gas legacyOptimized: 138333
// gas legacyOptimized code: 54600
// gas ssaCFGOptimized: 137801
// gas ssaCFGOptimized code: 42200
// f() -> 2
