struct S {
    uint[] x;
    uint[2**27 - 1] y;
}
contract C {
    function f() public pure {
        S memory s; // 32 + (2**27 - 1) * 32 == 2**32.
        s;
    }
}
// ----
// TypeError 1534: (102-112): Type too large for memory.
