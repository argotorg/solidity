contract C {
    function values() public returns (uint256) {
        return tx.frameindex;
    }
    function fields(uint256 i) public returns (uint256) {
        return tx.framemode(i);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// Warning 2018: (17-97): Function state mutability can be restricted to view
// Warning 2018: (102-193): Function state mutability can be restricted to view
