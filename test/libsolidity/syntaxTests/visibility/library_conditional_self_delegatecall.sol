library A {
    function g() public pure {}
}

library B {
    function g() public pure {}

    function f(bool b, bool c) public pure {
        (true ? B.g : B.g)();
        (b ? A.g : (c ? B.g : A.g))();
    }
}
// ----
// TypeError 6700: (145-165): Libraries cannot call their own functions externally.
// TypeError 6700: (175-204): Libraries cannot call their own functions externally.
