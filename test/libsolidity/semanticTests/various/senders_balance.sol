contract C {
    function f() public view returns (uint256) {
        return msg.sender.balance;
    }
}


contract D {
    C c = new C();

    constructor() payable {}

    function f() public view returns (uint256) {
        return c.f();
    }
}
// ----
// constructor(), 27 wei ->
// gas irOptimized: 113731
// gas irOptimized code: 49400
// gas legacy: 117876
// gas legacy code: 100600
// gas legacyOptimized: 113702
// gas legacyOptimized code: 53600
// gas ssaCFGOptimized: 112989
// gas ssaCFGOptimized code: 42200
// f() -> 27
