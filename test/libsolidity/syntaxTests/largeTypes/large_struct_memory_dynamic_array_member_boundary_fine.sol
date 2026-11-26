struct S {
    uint[] x;
    uint[2**27 - 2] y;
}
contract C {
    function f() public pure {
        S memory s; // 32 + (2**27 - 2) * 32 == 2**32 - 32
        s;
    }
}
// ----
