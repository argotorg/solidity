struct S {
    uint[2**40] x;
    function() internal f;
}
struct P {
    S[] s;
}
contract C {
    function f(S calldata) internal {}
    function g(P calldata) internal {}
}
// ----
// TypeError 4145: (111-121): Internal function types cannot be stored in calldata.
