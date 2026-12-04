contract C {
    struct S { bool f; }
    S s;
    bool[2] flags;
    function zero() internal pure returns (uint) { return 0; }
    // The self-assignment is nested inside the left-hand side of another assignment to the same variable.
    function f() internal {
        S storage x;
        (flags[(x = x).f ? 1 : 0], x) = (true, s);
        x;
    }
    // The left-hand side contains an internal function call, which starts a new control flow node.
    function g() internal {
        S storage x;
        (flags[zero()], x) = (true, x);
        x;
    }
    function h(bool b) internal {
        S storage x;
        (flags[b && flags[0] ? 1 : 0], x) = (true, x);
        x;
    }
}
// ----
// Warning 1599: (305-306): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (538-539): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (665-666): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
