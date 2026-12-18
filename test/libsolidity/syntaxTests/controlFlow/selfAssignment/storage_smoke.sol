contract C {
    struct S { bool f; }
    function f() internal pure {
        S storage s;
        s = s;
        s;
    }
    function g() internal pure {
        S storage s;
        (s) = (s);
        s;
    }
    function h() internal pure {
        S storage s;
        ((s)) = s;
        s;
    }
    function i() internal pure returns (S storage s) {
        s = s;
    }
}
// ----
// Warning 1599: (104-105): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (193-194): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (284-285): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (371-372): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
