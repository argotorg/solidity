contract C {
    uint public i;
    uint public k;

    constructor(uint newI, uint newK) {
        i = newI;
        k = newK;
    }
}
// ----
// constructor(): 2, 0 ->
// gas irOptimized: 81084
// gas irOptimized code: 19200
// gas legacy: 83613
// gas legacy code: 32000
// gas ssaCFGOptimized: 80990
// gas ssaCFGOptimized code: 17800
// i() -> 2
// k() -> 0
