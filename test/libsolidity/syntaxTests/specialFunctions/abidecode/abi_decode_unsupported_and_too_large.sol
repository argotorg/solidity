
struct S {
    function() internal f;
    uint[2**128] array;
}

contract C {
    function f(bytes memory data) public pure {
        abi.decode(data, (S));
    }
}
// ----
// TypeError 9611: (153-154): Decoding type struct S memory not supported.
// TypeError 6118: (153-154): Type too large for memory.
