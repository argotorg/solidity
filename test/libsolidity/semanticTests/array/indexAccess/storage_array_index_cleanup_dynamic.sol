contract C {
    uint8[] values;
    bytes longBytes;
    bytes shortBytes = "abc";

    constructor() {
        values = new uint8[](300);
        longBytes = new bytes(300);
    }

    function dirtyIndex() internal pure returns (uint8 index) {
        assembly { index := 0x101 }
    }

    function readWrite() public returns (uint8, uint8, uint8) {
        values[1] = 11;
        values[257] = 22;
        uint8 read = values[dirtyIndex()];
        values[dirtyIndex()] = 33;
        return (read, values[1], values[257]);
    }

    function readWriteLongBytes() public returns (bytes1, bytes1, bytes1) {
        longBytes[1] = 0x11;
        longBytes[257] = 0x22;
        bytes1 read = longBytes[dirtyIndex()];
        longBytes[dirtyIndex()] = 0x33;
        return (read, longBytes[1], longBytes[257]);
    }

    function readShortBytes() public returns (bytes1) {
        return shortBytes[dirtyIndex()];
    }
}
// ----
// readWrite() -> 11, 33, 22
// readWriteLongBytes() -> 0x1100000000000000000000000000000000000000000000000000000000000000, 0x3300000000000000000000000000000000000000000000000000000000000000, 0x2200000000000000000000000000000000000000000000000000000000000000
// readShortBytes() -> 0x6200000000000000000000000000000000000000000000000000000000000000
