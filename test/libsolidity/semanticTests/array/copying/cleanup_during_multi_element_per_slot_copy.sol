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
// gas irOptimized: 89141
// gas irOptimized code: 137600
// gas legacy: 100886
// gas legacy code: 271200
// gas legacyOptimized: 83030
// gas legacyOptimized code: 91400
// gas ssaCFGOptimized: 88189
// gas ssaCFGOptimized code: 131600
// f() -> 0
