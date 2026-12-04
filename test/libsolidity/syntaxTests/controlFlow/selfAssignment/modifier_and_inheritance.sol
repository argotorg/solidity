contract A {
    struct S { bool f; }
    modifier m() {
        S storage x;
        x = x;
        x;
        _;
    }
    function f() internal view m {}
    function g() internal view m {}
    function h() internal pure {
        S storage x;
        x = x;
        x;
    }
}
contract C is A {
    function test() internal view {
        f();
        g();
        h();
    }
}
// ----
// Warning 1599: (90-91): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (259-260): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
