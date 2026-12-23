contract C {
    uint256 x;

    function f() public returns (uint256) {
        x = 3;
        return 1;
    }
}


interface CView {
    function f() external view returns (uint256);
}


interface CPure {
    function f() external pure returns (uint256);
}


contract D {
    function f() public returns (uint256) {
        return (new C()).f();
    }

    function fview() public returns (uint256) {
        return (CView(address(new C()))).f();
    }

    function fpure() public returns (uint256) {
        return (CPure(address(new C()))).f();
    }
}
// ----
// f() -> 0x1 # This should work, next should throw #
// gas legacy: 76495
// gas legacy code: 25600
// fview() -> FAILURE
// gas irOptimized: 16505125
// gas irOptimized code: 11000
// gas legacy: 16490745
// gas legacy code: 25600
// gas legacyOptimized: 16502951
// gas legacyOptimized code: 13200
// gas ssaCFGOptimized: 16506497
// gas ssaCFGOptimized code: 9600
// fpure() -> FAILURE
// gas irOptimized: 16505126
// gas irOptimized code: 11000
// gas legacy: 16490745
// gas legacy code: 25600
// gas legacyOptimized: 16502951
// gas legacyOptimized code: 13200
// gas ssaCFGOptimized: 16506498
// gas ssaCFGOptimized code: 9600
