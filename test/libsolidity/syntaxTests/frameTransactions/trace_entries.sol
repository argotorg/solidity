contract C {
    function balances(uint256 i) public view {
        address a = tx.balanceaddress(i);
        uint256 before = tx.balancebefore(i);
        uint256 after_ = tx.balanceafter(i);
        a; before; after_;
    }
    function slots(uint256 i) public view {
        address a = tx.slotaddress(i);
        bytes32 before = tx.slotbefore(i);
        bytes32 after_ = tx.slotafter(i);
        bytes32 key = tx.slotkey(i);
        a; before; after_; key;
    }
    function codes(uint256 i) public view {
        address a = tx.codeaddress(i);
        bytes32 before = tx.codebefore(i);
        bytes32 after_ = tx.codeafter(i);
        a; before; after_;
    }
    function nonces(uint256 i) public view {
        address a = tx.nonceaddress(i);
        uint256 before = tx.noncebefore(i);
        uint256 after_ = tx.nonceafter(i);
        a; before; after_;
    }
    function events(uint256 i) public view {
        address a = tx.eventaddress(i);
        uint256 topicCount = tx.eventtopiccount(i);
        uint256 dataLength = tx.eventdatalength(i);
        bytes memory data = tx.eventdata(i);
        a; topicCount; dataLength; data;
    }
    function topics(uint256 i) public view {
        bytes32 topic0 = tx.eventtopic0(i);
        bytes32 topic1 = tx.eventtopic1(i);
        bytes32 topic2 = tx.eventtopic2(i);
        bytes32 topic3 = tx.eventtopic3(i);
        topic0; topic1; topic2; topic3;
    }
}
// ====
// EVMVersion: >=@future
// ----
