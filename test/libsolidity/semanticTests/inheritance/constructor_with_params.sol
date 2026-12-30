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
// gas irOptimized: 80764
// gas irOptimized code: 15200
// gas legacy: 83613
// gas legacy code: 32000
// gas ssaCFGOptimized: 80670
// gas ssaCFGOptimized code: 13800
// i() -> 2
// k() -> 0
