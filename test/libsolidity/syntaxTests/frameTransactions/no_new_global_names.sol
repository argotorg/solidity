// The members of `tx` do not declare names in the global scope, so contracts that have functions or
// variables of these names (for example ERC-20 tokens) are unaffected.
contract Token {
    mapping(address => uint256) public allowance;
    uint256 public nonce;
    address public sender;

    function approve(address spender, uint256 amount) public returns (bool) {
        allowance[spender] = amount;
        return true;
    }
    function hasclaim(address) public pure returns (bool) { return false; }
    function framemode(uint256 index) public pure returns (uint256) { return index; }
}
// ====
// EVMVersion: >=bogota
// ----
