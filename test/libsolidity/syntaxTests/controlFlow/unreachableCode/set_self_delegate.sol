contract C {
    function f(address delegate) public returns (uint256) {
        setselfdelegate(delegate);
        return 1;
    }
    function g(bool condition, address delegate) public returns (uint256) {
        if (condition)
            setselfdelegate(delegate);
        else
            return 2;
        uint256 x = 3;
        return x;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// Warning 5740: (116-124): Unreachable code.
// Warning 5740: (313-344): Unreachable code.
