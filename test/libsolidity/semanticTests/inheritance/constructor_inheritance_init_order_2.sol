contract A {
    uint x = 42;
    function f() public returns(uint256) {
        return x;
    }
}
contract B is A {
    uint public y = f();
}
// ----
// constructor() ->
// gas irOptimized: 99038
// gas irOptimized code: 15200
// gas legacy: 100987
// gas legacy code: 32600
// gas legacyOptimized: 99145
// gas legacyOptimized code: 16200
// gas ssaCFGOptimized: 98945
// gas ssaCFGOptimized code: 13800
// y() -> 42
