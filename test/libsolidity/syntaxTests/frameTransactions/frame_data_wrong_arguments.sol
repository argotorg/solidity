contract C {
    function f(uint256 i) public view {
        tx.framedataword(i);
        tx.framedataword(i, i, i);
        tx.framedata();
        tx.framedata(i, i);
        uint256 word = tx.framedataword(i, 0);
        bytes calldata data = tx.framedata(i);
        string memory text = tx.framedata(i);
        data; word; text;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 6160: (61-80): Wrong argument count for function call: 1 arguments given but expected 2.
// TypeError 6160: (90-115): Wrong argument count for function call: 3 arguments given but expected 2.
// TypeError 6160: (125-139): Wrong argument count for function call: 0 arguments given but expected 1.
// TypeError 6160: (149-167): Wrong argument count for function call: 2 arguments given but expected 1.
// TypeError 9574: (177-214): Type bytes32 is not implicitly convertible to expected type uint256.
// TypeError 9574: (224-261): Type bytes memory is not implicitly convertible to expected type bytes calldata.
// TypeError 9574: (271-307): Type bytes memory is not implicitly convertible to expected type string memory.
