contract C {
    uint public i;
    constructor(uint newI) {
        i = newI;
    }
}
contract D {
    C c;
    constructor(uint v) {
        c = new C{salt: "abc"}(v);
    }
    function f() public returns (uint r) {
        return c.i();
    }
}
// ====
// EVMVersion: >=constantinople
// ----
// constructor(): 2 ->
// gas irOptimized: 138785
// gas irOptimized code: 49400
// gas legacy: 146001
// gas legacy code: 95600
// gas legacyOptimized: 138565
// gas legacyOptimized code: 54600
// gas ssaCFGOptimized: 137977
// gas ssaCFGOptimized code: 42200
// f() -> 2
