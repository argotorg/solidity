contract C {
    uint[] data;

    // A function that ends in `setselfdelegate` does not need to return, like one that ends in `revert`.
    function f(address delegate) internal returns (uint[] storage r) {
        setselfdelegate(delegate);
    }
    function g(bool condition, address delegate) internal returns (uint[] storage r) {
        if (condition)
            setselfdelegate(delegate);
        else
            r = data;
    }
    function h(bool condition, address delegate) internal returns (uint[] storage r) {
        if (condition)
            setselfdelegate(delegate);
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 3464: (506-522): This variable is of storage pointer type and can be returned without prior assignment, which would lead to undefined behaviour.
