contract C {
    function f() public {
        ecrecover.gas();
    }
}
// ----
// Info 5117: (47-56): Due to security concerns, ECRecover precompile will be deprecated at some point in the future, and its use is thus discouraged.
// TypeError 9582: (47-60): Member "gas" not found or not visible after argument-dependent lookup in function (bytes32,uint8,bytes32,bytes32) pure returns (address).
