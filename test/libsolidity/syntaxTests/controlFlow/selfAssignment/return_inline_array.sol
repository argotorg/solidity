contract C {
    struct S { bool f; }
    S s;
    // Inline arrays are tuple expressions, but their components are not separate return values.
    function f() internal pure returns (bool[3] memory) {
        return [true, false, true];
    }
    function g() internal pure returns (uint[2][2] memory) {
        return [[uint(1), 2], [uint(3), 4]];
    }
    // Single-element inline array, unwrapped like a parenthesized expression.
    function h() internal pure returns (bool[1] memory) {
        return [true];
    }
    // Inline array as one component of a multi-value return.
    function i() internal pure returns (bool[2] memory, uint) {
        return ([true, false], 1);
    }
    // Returning an assigned storage pointer alongside an inline array.
    function j() internal view returns (S storage x, bool[2] memory) {
        x = s;
        return (x, [true, false]);
    }
}
// ----
