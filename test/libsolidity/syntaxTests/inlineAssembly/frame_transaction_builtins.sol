contract C {
    function f() public view returns (uint256 sender, uint256 mode, uint256 word, uint256 claimed) {
        assembly {
            sender := txparam(2)
            mode := frameparam(1, 0)
            word := framedataload(0, 1)
            framedatacopy(0, 0, 32, 1)
            claimed := hasclaim(sender, mload(0), word)
        }
    }
    function g() public {
        assembly {
            approve(0, 0, 3)
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
