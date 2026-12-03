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
