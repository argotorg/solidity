contract C {
    function values() public pure returns (uint256) {
        return tx.frameindex;
    }
    function fields(uint256 i) public pure returns (uint256) {
        return tx.framemode(i);
    }
    function dataWord(uint256 i) public pure returns (bytes32) {
        return tx.framedataword(i, 0);
    }
    function data(uint256 i) public pure returns (bytes memory) {
        return tx.framedata(i);
    }
    function claim(bytes32 key) public pure returns (bool) {
        return tx.hasclaim(address(1), key, key);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 2527: (82-95): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (181-196): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (284-306): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (395-410): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (494-527): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
