contract C {
    struct S { bool f; }
    S s;
    function f() internal view {
        S storage x;
        S storage y;
        (x, y) = (x, s);
        x;
        y;
    }
    function g() internal view {
        S storage x;
        S storage y;
        S storage z;
        (x, (y, z)) = (s, (y, s));
        x;
        y;
        z;
    }
    function h() internal view {
        S storage x;
        S storage y;
        (x, , y) = (s, 1, y);
        x;
        y;
    }
}
// ----
// Warning 1599: (140-141): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (298-299): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (446-447): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
