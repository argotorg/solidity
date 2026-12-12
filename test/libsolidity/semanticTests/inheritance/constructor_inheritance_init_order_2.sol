contract A {
    uint x = 42;
    function f() public returns(uint256) {
        return x;
    }
}
contract B is A {
    uint public y = f();
}
// ====
// targetContract: B
// ----
// constructor() ->
// gas irOptimized: 99350
// gas irOptimized code: 19200
// gas legacy: 100973
// gas legacy code: 32600
// gas legacyOptimized: 99137
// gas legacyOptimized code: 16200
// gas ssaCFGOptimized: 99257
// gas ssaCFGOptimized code: 17800
// y() -> 42
