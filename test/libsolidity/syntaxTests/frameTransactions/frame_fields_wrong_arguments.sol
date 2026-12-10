contract C {
    function f(uint256 i, int256 negative, address a) public view {
        tx.framemode();
        tx.framemode(i, i);
        tx.framemode(negative);
        tx.framemode(a);
        tx.framemode(true);
        uint256 atomic = tx.frameatomic(i);
        bool target = tx.frametarget(i);
        address mode = tx.framemode(i);
        tx.framemode({index: i});
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 6160: (89-103): Wrong argument count for function call: 0 arguments given but expected 1.
// TypeError 6160: (113-131): Wrong argument count for function call: 2 arguments given but expected 1.
// TypeError 9553: (154-162): Invalid type for argument in function call. Invalid implicit conversion from int256 to uint256 requested.
// TypeError 9553: (186-187): Invalid type for argument in function call. Invalid implicit conversion from address to uint256 requested.
// TypeError 9553: (211-215): Invalid type for argument in function call. Invalid implicit conversion from bool to uint256 requested.
// TypeError 9574: (226-260): Type bool is not implicitly convertible to expected type uint256.
// TypeError 9574: (270-301): Type address is not implicitly convertible to expected type bool.
// TypeError 9574: (311-341): Type uint256 is not implicitly convertible to expected type address.
// TypeError 4974: (351-375): Named argument "index" does not match function declaration.
