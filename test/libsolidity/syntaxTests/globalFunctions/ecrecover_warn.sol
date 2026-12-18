contract C {
    function call(bytes32 h, uint8 v, bytes32 r, bytes32 s) public pure returns (address) {
        return ecrecover(h, v, r, s);
    }

    function parenthesizedCall(bytes32 h, uint8 v, bytes32 r, bytes32 s) public pure returns (address) {
        return (ecrecover)(h, v, r, s);
    }

    function noCall() public pure {
        ecrecover;
    }
}
// ----
// Info 5117: (120-129): Due to security concerns, ECRecover precompile will be deprecated at some point in the future, and its use is thus discouraged.
// Info 5117: (271-280): Due to security concerns, ECRecover precompile will be deprecated at some point in the future, and its use is thus discouraged.
// Info 5117: (346-355): Due to security concerns, ECRecover precompile will be deprecated at some point in the future, and its use is thus discouraged.
// Warning 6133: (346-355): Statement has no effect.
