contract C {
    function f(uint256 i) public view {
        tx.balanceaddress(i);
        tx.slotkey(i);
        tx.codeafter(i);
        tx.nonceafter(i);
        tx.eventtopic3(i);
        tx.eventdatalength(i);
        tx.eventdata(i);
    }
}
// ====
// EVMVersion: <@future
// ----
// TypeError 5214: (61-78): "balanceaddress" is not supported by the VM version.
// TypeError 5214: (91-101): "slotkey" is not supported by the VM version.
// TypeError 5214: (114-126): "codeafter" is not supported by the VM version.
// TypeError 5214: (139-152): "nonceafter" is not supported by the VM version.
// TypeError 5214: (165-179): "eventtopic3" is not supported by the VM version.
// TypeError 5214: (192-210): "eventdatalength" is not supported by the VM version.
// TypeError 5214: (223-235): "eventdata" is not supported by the VM version.
