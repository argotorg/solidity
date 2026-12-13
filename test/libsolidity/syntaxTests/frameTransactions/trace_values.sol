contract C {
    function f() public view {
        uint256 balances = tx.balancechanges;
        uint256 slots = tx.slotchanges;
        uint256 codes = tx.codechanges;
        uint256 nonces = tx.noncechanges;
        uint256 events = tx.eventcount;
        uint256 precharge = tx.gasprecharge;
        address payer = tx.gaspayer;
        balances; slots; codes; nonces; events; precharge; payer;
    }
}
// ====
// EVMVersion: >=@future
// ----
