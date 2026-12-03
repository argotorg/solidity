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
