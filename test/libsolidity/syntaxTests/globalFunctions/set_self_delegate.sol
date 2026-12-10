contract C {
    function f(address payable delegate) public {
        setselfdelegate(delegate);
    }
    function g() public {
        setselfdelegate(address(this));
    }
}
// ====
// EVMVersion: >=bogota
// ----
