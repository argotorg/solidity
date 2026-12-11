contract Creator {
    uint256 public r;
    address public ch;

    constructor(address[3] memory s, uint256 x) {
        r = x;
        ch = s[2];
    }
}
// ----
// constructor(): 1, 2, 3, 4 ->
// gas irOptimized: 103696
// gas irOptimized code: 17400
// gas legacy: 115185
// gas legacy code: 59000
// gas legacyOptimized: 104908
// gas legacyOptimized code: 23800
// gas ssaCFGOptimized: 103217
// gas ssaCFGOptimized code: 15200
// r() -> 4
// ch() -> 3
