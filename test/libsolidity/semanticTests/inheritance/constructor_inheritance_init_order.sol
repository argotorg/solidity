contract A {
    uint x;
    constructor() {
        x = 42;
    }
    function f() public returns(uint256) {
        return x;
    }
}
contract B is A {
    uint public y = f();
}
// ====
// compileViaYul: true
// targetContract: B
// ----
// constructor() ->
// gas irOptimized: 99030
// gas irOptimized code: 15200
// gas ssaCFGOptimized: 98937
// gas ssaCFGOptimized code: 13800
// y() -> 42
