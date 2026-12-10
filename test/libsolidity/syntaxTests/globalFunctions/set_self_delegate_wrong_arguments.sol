contract C {
    function f(address delegate, bytes32 word) public {
        setselfdelegate();
        setselfdelegate(delegate, delegate);
        setselfdelegate(word);
        setselfdelegate(1);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 6160: (77-94): Wrong argument count for function call: 0 arguments given but expected 1.
// TypeError 6160: (104-139): Wrong argument count for function call: 2 arguments given but expected 1.
// TypeError 9553: (165-169): Invalid type for argument in function call. Invalid implicit conversion from bytes32 to address requested.
// TypeError 9553: (196-197): Invalid type for argument in function call. Invalid implicit conversion from int_const 1 to address requested.
