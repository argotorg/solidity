library A {
    function g(uint x) public pure returns (uint) { return x + 1; }
    function h(uint x) public pure returns (uint) { return x + 2; }
}

library B {
    function f(bool b) public pure returns (uint) {
        return (b ? A.g : A.h)(1);
    }
}
// ----
