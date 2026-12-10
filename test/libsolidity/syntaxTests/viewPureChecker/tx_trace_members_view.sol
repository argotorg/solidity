contract C {
    function values() public view returns (uint256) {
        return tx.balancechanges + tx.eventcount + tx.gasprecharge + uint160(tx.gaspayer);
    }
    function entries(uint256 i) public view returns (uint256) {
        return uint160(tx.slotaddress(i)) + uint256(tx.slotkey(i)) + tx.eventdata(i).length;
    }
}
// ====
// EVMVersion: >=@future
// ----
