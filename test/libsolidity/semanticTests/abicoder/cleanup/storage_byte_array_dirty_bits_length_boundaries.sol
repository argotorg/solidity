contract C {
    string s;

    // Sets all bits of the data area, including the unused ones past the end of the string.
    function fill(uint length) internal {
        uint slotValue = length < 32 ? ~uint(0xff) | length * 2 : length * 2 + 1;
        assembly {
            sstore(s.slot, slotValue)
            mstore(0, s.slot)
            let dataPos := keccak256(0, 0x20)
            sstore(dataPos, not(0))
            sstore(add(dataPos, 1), not(0))
        }
    }

    function padded(uint length) public returns (bytes memory) {
        fill(length);
        return abi.encode(s, s);
    }

    function packed(uint length) public returns (bytes memory) {
        fill(length);
        return abi.encodePacked(s, s);
    }
}
// ----
// padded(uint256): 0 -> 0x20, 0x80, 0x40, 0x60, 0, 0
// padded(uint256): 1 -> 0x20, 0xc0, 0x40, 0x80, 1, left(0xff), 1, left(0xff)
// padded(uint256): 31 -> 0x20, 0xc0, 0x40, 0x80, 31, 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff00, 31, 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff00
// padded(uint256): 32 -> 0x20, 0xc0, 0x40, 0x80, 32, -1, 32, -1
// padded(uint256): 33 -> 0x20, 0x0100, 0x40, 0xa0, 33, -1, left(0xff), 33, -1, left(0xff)
// padded(uint256): 64 -> 0x20, 0x0100, 0x40, 0xa0, 64, -1, -1, 64, -1, -1
// packed(uint256): 1 -> 0x20, 2, left(0xffff)
// packed(uint256): 33 -> 0x20, 66, -1, -1, left(0xffff)
