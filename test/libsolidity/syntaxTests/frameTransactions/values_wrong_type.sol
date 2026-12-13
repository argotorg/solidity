contract C {
    function f() public view {
        uint256 a = tx.sender;
        address b = tx.sighash;
        bytes32 c = tx.framecount;
        uint256 d = tx.sighash;
        address payable e = tx.sender;
        a; b; c; d; e;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 9574: (52-73): Type address is not implicitly convertible to expected type uint256.
// TypeError 9574: (83-105): Type bytes32 is not implicitly convertible to expected type address.
// TypeError 9574: (115-140): Type uint256 is not implicitly convertible to expected type bytes32.
// TypeError 9574: (150-172): Type bytes32 is not implicitly convertible to expected type uint256.
// TypeError 9574: (182-211): Type address is not implicitly convertible to expected type address payable.
