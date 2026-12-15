contract C {
    uint32[] s;
    constructor()
    {
        s.push();
        s.push();
    }
    function f() external returns (uint)
    {
        (s[1], s) = (4, [0]);
        s = [0];
        s.push();
        return s[1];
        // used to return 4 via IR.
    }
}
// ----
// constructor()
// gas irOptimized: 89157
// gas irOptimized code: 137800
// gas legacy: 100902
// gas legacy code: 271400
// gas legacyOptimized: 83062
// gas legacyOptimized code: 91800
// gas ssaCFGOptimized: 88269
// gas ssaCFGOptimized code: 132600
// f() -> 0
