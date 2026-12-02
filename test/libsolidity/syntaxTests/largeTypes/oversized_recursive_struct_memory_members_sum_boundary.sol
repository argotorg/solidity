struct S {
    S[] recursive;
    uint[2**27 - 1] array;
}
contract C {
    function f() internal pure {
        S memory s;
        s;
    }
}
// ----
// TypeError 1534: (113-123): Type too large for memory.
