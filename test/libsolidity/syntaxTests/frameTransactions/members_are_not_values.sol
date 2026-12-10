contract C {
    function f() public {
        function (uint256) view external returns (uint256) pointer = tx.framemode;
        function (uint256) external pointer2 = tx.approve;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 9574: (47-120): Type function (uint256) view returns (uint256) is not implicitly convertible to expected type function (uint256) view external returns (uint256). Special functions cannot be converted to function types.
// TypeError 6675: (169-179): Member "approve" not unique after argument-dependent lookup in tx.
