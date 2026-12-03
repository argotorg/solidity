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
