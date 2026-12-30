contract C {
    function f() public pure {
        uint[2**25][2][2] memory x; // 2**25 * 32 * 2 * 2 == 2**32.
        x;
    }
}
// ----
// TypeError 1534: (52-78): Type too large for memory.
