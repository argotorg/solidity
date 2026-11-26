struct S {
    uint[2**26] x;
}
struct T {
    uint[2**25] y;
}
contract C {
    function f(S[2] calldata) external pure {}
    function g(T[2][2] calldata) external pure {}
}
// ----
// TypeError 1534: (92-105): Type too large for calldata.
// TypeError 1534: (139-155): Type too large for calldata.
