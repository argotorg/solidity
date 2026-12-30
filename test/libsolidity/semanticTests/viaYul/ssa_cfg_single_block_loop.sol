// A loop without an exit condition and without a branch in its body is a single block that jumps to itself.
contract C {
    function f() public pure {
        uint[2] memory x;
        for (;;) x[0] = 1;
    }
    function step(uint[2] memory x) internal pure {
        x[0]++;
        if (x[0] == 3)
            assembly { return(x, 32) }
    }
    function g() public pure returns (uint) {
        uint[2] memory x;
        for (;;) step(x);
    }
}
// ----
// f() -> FAILURE
// g() -> 3
