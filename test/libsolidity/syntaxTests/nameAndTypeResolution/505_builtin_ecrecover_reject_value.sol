contract C {
    function f() public {
        ecrecover.value();
    }
}
// ----
// Info 5117: (47-56): Due to security concerns, ECRecover precompile will be deprecated at some point in the future, and its use is thus discouraged.
// TypeError 8820: (47-62): Member "value" is only available for payable functions.
