contract C {
    struct S { bool f; }
    function f() internal view returns (S storage x) {
        return x;
    }
    function g() internal view {
        S storage x;
        S storage y;
        (x, y) = (y, x);
        x;
        y;
    }
    function h() internal view {
        S storage x;
        x;
        x = x;
        x;
    }
}
// ----
// TypeError 3464: (108-109): This variable is of storage pointer type and can be accessed without prior assignment, which would lead to undefined behaviour.
// TypeError 3464: (307-308): This variable is of storage pointer type and can be accessed without prior assignment, which would lead to undefined behaviour.
