contract C {
    struct S { bool f; }
    S s;
    function id(S storage x) internal pure returns (S storage) {
        return x;
    }
    // The unassigned pointer is accessed in its own assignment, without the right-hand side being the variable itself.
    function f(bool b) internal view {
        S storage x;
        x = b ? x : s;
        x;
    }
    function g() internal pure {
        S storage x;
        x = id(x);
        x;
    }
    function h() internal pure {
        S storage x;
        S storage y;
        x = (y = x);
        x;
        y;
    }
    function i() internal pure {
        S storage x;
        S storage y;
        (x, y) = (y, x);
        x;
        y;
    }
}
// ----
// Warning 1599: (332-333): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (425-426): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (538-539): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (663-664): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (666-667): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
