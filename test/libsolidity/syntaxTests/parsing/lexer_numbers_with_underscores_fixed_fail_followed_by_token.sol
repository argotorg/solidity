contract C {
    function f(bool b, uint[] calldata p) public pure {
        fixed x = 2._0+1;
        fixed y = b ? 2._0:3;
        g(2._0,3);
        p[2._0:3];
    }
    function g(fixed, uint) internal pure {}
}
// ----
// SyntaxError 3891: (87-91): Invalid use of underscores in number literal. No underscores in front of the fraction part allowed.
// SyntaxError 3891: (117-121): Invalid use of underscores in number literal. No underscores in front of the fraction part allowed.
// SyntaxError 3891: (135-139): Invalid use of underscores in number literal. No underscores in front of the fraction part allowed.
// SyntaxError 3891: (154-158): Invalid use of underscores in number literal. No underscores in front of the fraction part allowed.
