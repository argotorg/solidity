struct S {
    mapping(uint => uint) m;
}
struct T {
    S[2] s;
}
contract C {
    function f(bytes memory data) public pure {
        abi.decode(data, (S));
        abi.decode(data, (T));
        abi.decode(data, (S[]));
        abi.decode(data, (uint, S[2], uint));
    }
}
// ----
// TypeError 9611: (154-155): Decoding type struct S memory not supported.
// TypeError 9611: (185-186): Decoding type struct T memory not supported.
// TypeError 9611: (216-219): Decoding type struct S[] memory not supported.
// TypeError 9611: (255-259): Decoding type struct S[2] memory not supported.
