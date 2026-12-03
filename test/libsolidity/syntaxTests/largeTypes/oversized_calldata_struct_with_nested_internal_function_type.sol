struct S {
    function() internal f;
}
struct P {
    S s;
    uint[2**40] x;
}
contract C {
    function f(P calldata) internal {}
    function g(P[2] calldata) internal {}
}
// ----
// TypeError 4145: (109-119): Internal function types cannot be stored in calldata.
