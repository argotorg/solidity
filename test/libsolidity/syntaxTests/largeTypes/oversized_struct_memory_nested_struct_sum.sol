// The total size of M is 2**31; 2**26 elements, each of size 2**5 = 32 bytes.
struct M {
    uint[2**26] a;
}
// The total size of N is 2**31 * 2 == 2**32
struct N {
    M a;
    M b;
}
contract C {
    function f() public pure {
        N memory n;
        n;
    }
}
// ----
// TypeError 1534: (239-249): Type too large for memory.
