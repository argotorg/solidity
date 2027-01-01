contract C {
    uint256 constant LEN = 3;
    uint256[LEN] public a;

    constructor(uint256[LEN] memory _a) {
        a = _a;
    }
}
// ----
// constructor(): 1, 2, 3 ->
// gas irOptimized: 124959
// gas irOptimized code: 14400
// gas legacy: 142553
// gas legacy code: 46200
// gas legacyOptimized: 126278
// gas legacyOptimized code: 23400
// gas ssaCFGOptimized: 124659
// gas ssaCFGOptimized code: 12800
// a(uint256): 0 -> 1
// a(uint256): 1 -> 2
// a(uint256): 2 -> 3
