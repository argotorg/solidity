contract C {
    function values() public pure returns (uint256) {
        return tx.eventcount;
    }
    function entries(uint256 i) public pure returns (bytes32) {
        return tx.slotkey(i);
    }
    function data(uint256 i) public pure returns (bytes memory) {
        return tx.eventdata(i);
    }
}
// ====
// EVMVersion: >=@future
// ----
// TypeError 2527: (82-95): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (182-195): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
// TypeError 2527: (284-299): Function declared as pure, but this expression (potentially) reads from the environment or state and thus requires "view".
