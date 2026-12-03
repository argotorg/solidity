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
