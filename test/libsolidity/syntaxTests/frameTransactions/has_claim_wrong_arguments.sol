contract C {
    function f(bytes32 key, uint256 number) public view {
        tx.hasclaim(address(1), key);
        tx.hasclaim(address(1), key, key, key);
        tx.hasclaim(key, key, key);
        tx.hasclaim(address(1), number, key);
        tx.hasclaim(address(1), key, number);
        uint256 result = tx.hasclaim(address(1), key, key);
        result;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 6160: (79-107): Wrong argument count for function call: 2 arguments given but expected 3.
// TypeError 6160: (117-155): Wrong argument count for function call: 4 arguments given but expected 3.
// TypeError 9553: (177-180): Invalid type for argument in function call. Invalid implicit conversion from bytes32 to address requested.
// TypeError 9553: (225-231): Invalid type for argument in function call. Invalid implicit conversion from uint256 to bytes32 requested.
// TypeError 9553: (276-282): Invalid type for argument in function call. Invalid implicit conversion from uint256 to bytes32 requested.
// TypeError 9574: (293-343): Type bool is not implicitly convertible to expected type uint256.
