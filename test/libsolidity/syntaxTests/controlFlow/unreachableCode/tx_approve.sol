contract C {
    function f() public returns (uint256) {
        tx.approve(3);
        return 1;
    }
    function g(bool condition) public returns (uint256) {
        if (condition)
            tx.approve(3, "data");
        else
            return 2;
        uint256 x = 3;
        return x;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// Warning 5740: (88-96): Unreachable code.
// Warning 5740: (263-294): Unreachable code.
