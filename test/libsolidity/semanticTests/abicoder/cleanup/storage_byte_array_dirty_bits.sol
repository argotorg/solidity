contract C {
    bytes s;

    function shortEncoded() public returns (bytes memory) {
        assembly {
            sstore(s.slot, 0x41ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff02)
        }
        return abi.encode(s);
    }

    function longEncoded() public returns (bytes memory) {
        assembly {
            sstore(s.slot, 67)
            mstore(0, s.slot)
            let dataPos := keccak256(0, 0x20)
            sstore(dataPos, 0x4141414141414141414141414141414141414141414141414141414141414141)
            sstore(add(dataPos, 1), 0x42ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff)
        }
        return abi.encode(s);
    }
}
// ----
// shortEncoded() -> 0x20, 0x60, 0x20, 1, 0x4100000000000000000000000000000000000000000000000000000000000000
// longEncoded() -> 0x20, 0x80, 0x20, 33, 0x4141414141414141414141414141414141414141414141414141414141414141, 0x4200000000000000000000000000000000000000000000000000000000000000
