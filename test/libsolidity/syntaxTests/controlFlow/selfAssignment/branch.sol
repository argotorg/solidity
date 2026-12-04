contract C {
    struct S { bool f; }
    S s;
    function f(bool b) internal view {
        S storage x;
        if (b)
            x = x;
        else
            x = s;
        x;
    }
    function g(bool b) internal view {
        S storage x;
        while (b)
            x = x;
        x = s;
        x;
    }
    function h(bool b) internal view {
        S storage x;
        b && (x = x).f;
        x = s;
        x;
    }
}
// ----
// Warning 1599: (138-139): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (284-285): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (397-398): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
