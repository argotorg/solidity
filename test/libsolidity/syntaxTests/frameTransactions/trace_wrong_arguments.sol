contract C {
    function f(uint256 i, address a) public view {
        tx.balanceaddress();
        tx.slotkey(i, i);
        tx.eventtopic0(a);
        tx.eventdata(true);
        uint256 payer = tx.gaspayer;
        address count = tx.eventcount;
        uint256 slot = tx.slotkey(i);
        uint256 data = tx.eventdata(i);
        payer; count; slot; data;
    }
}
// ====
// EVMVersion: >=@future
// ----
// TypeError 6160: (72-91): Wrong argument count for function call: 0 arguments given but expected 1.
// TypeError 6160: (101-117): Wrong argument count for function call: 2 arguments given but expected 1.
// TypeError 9553: (142-143): Invalid type for argument in function call. Invalid implicit conversion from address to uint256 requested.
// TypeError 9553: (167-171): Invalid type for argument in function call. Invalid implicit conversion from bool to uint256 requested.
// TypeError 9574: (182-209): Type address is not implicitly convertible to expected type uint256.
// TypeError 9574: (219-248): Type uint256 is not implicitly convertible to expected type address.
// TypeError 9574: (258-286): Type bytes32 is not implicitly convertible to expected type uint256.
// TypeError 9574: (296-326): Type bytes memory is not implicitly convertible to expected type uint256.
