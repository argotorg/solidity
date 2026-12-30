struct S {
    uint x;
}
contract C {
    function f() public pure {
        S[2**27 - 1] memory s;
        s;
    }
}
// ----
