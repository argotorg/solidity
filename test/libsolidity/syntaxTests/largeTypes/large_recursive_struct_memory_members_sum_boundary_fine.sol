struct S {
    S[] s;
    uint[2**27 - 2] array;
}
contract C {
    function f() internal pure {
        S memory s; // 32 + (2**27 - 2) * 32 == 2**32 - 32
        s;
    }
}
// ----
