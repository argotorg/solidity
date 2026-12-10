contract C {
    function approveTx() external {
        tx.approve(1);
    }

    function g(address payable recipient) external {
        this.approveTx();
        recipient.transfer(0);
    }
}
// ====
// EVMVersion: >=bogota
// SMTEngine: chc
// SMTShowProvedSafe: yes
// SMTTargets: balance
// ----
// Warning 9207: (166-184): 'transfer' is deprecated and scheduled for removal. Use 'call{value: <amount>}("")' instead.
// Info 9576: (166-187): CHC: Insufficient funds check is safe!
