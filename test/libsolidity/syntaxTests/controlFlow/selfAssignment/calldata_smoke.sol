contract C {
    function f(uint[] calldata) external pure {
        uint[] calldata x;
        x = x;
        x;
    }
    function g() internal pure returns (uint[] calldata x) {
        x = x;
    }
}
// ----
