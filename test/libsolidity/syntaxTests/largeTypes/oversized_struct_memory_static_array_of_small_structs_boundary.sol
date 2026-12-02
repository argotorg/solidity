struct S {
    uint x;
}
contract C {
    function f() public pure {
        S[2**27] memory s; // 2**27 * 32 == 2**32
        s;
    }
}
// ----
// TypeError 1534: (77-94): Type too large for memory.
