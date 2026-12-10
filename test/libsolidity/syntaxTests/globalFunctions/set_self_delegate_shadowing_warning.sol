// In the Bogota EVM version the name is a global function, and a declaration of it is reported like any other
// shadowing of a global.
contract C {
    function setselfdelegate(address) public pure returns (bool) { return true; }
}
// ====
// EVMVersion: >=bogota
// ----
// Warning 2319: (154-231): This declaration shadows a builtin symbol.
