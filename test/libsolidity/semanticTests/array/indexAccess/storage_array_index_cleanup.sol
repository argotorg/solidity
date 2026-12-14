contract C {
    uint256[300] values;
    uint8[300] packed;

    function dirtyIndex() internal pure returns (uint8 index) {
        assembly { index := 0x101 }
    }

    function read() public returns (uint256) {
        values[1] = 111;
        values[257] = 222;
        return values[dirtyIndex()];
    }

    function write() public returns (uint256, uint256) {
        values[1] = 111;
        values[257] = 222;
        values[dirtyIndex()] = 333;
        return (values[1], values[257]);
    }

    function readPacked() public returns (uint8) {
        packed[1] = 11;
        packed[257] = 22;
        return packed[dirtyIndex()];
    }

    function writePacked() public returns (uint8, uint8) {
        packed[1] = 11;
        packed[257] = 22;
        packed[dirtyIndex()] = 33;
        return (packed[1], packed[257]);
    }
}
// ----
// read() -> 111
// write() -> 333, 222
// readPacked() -> 11
// writePacked() -> 33, 22
