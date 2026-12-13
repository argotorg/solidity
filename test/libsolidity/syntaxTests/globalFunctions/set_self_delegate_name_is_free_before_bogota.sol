// Before the Bogota EVM version the name is not declared, so it can be used for a function or a variable.
contract C {
    uint256 public setselfdelegate;
    function g() public view returns (uint256) {
        return setselfdelegate;
    }
}
// ====
// EVMVersion: <bogota
// ----
