contract C {
    function f() public pure {
        uint[2**27 - 1][1] memory x; // (2**27 - 1) * 32 = 2**32 - 32
        x;
    }
    function g() public pure {
        uint[2**25 - 1][2][2] memory y; // (2**25 - 1) * 32 * 2 * 2 == 2**32 - 128
        y;
    }
}
// ----
