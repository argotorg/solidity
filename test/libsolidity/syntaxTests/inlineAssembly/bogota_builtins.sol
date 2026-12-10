contract C {
    function f() public view returns (uint256 ret) {
        assembly {
            let current := txparam(0x0a)
            ret := frameparam(current, 0x02)
            ret := add(ret, framedataload(0, current))
            framedatacopy(0, 0, 32, current)
            ret := add(ret, hasclaim(0x81a1, 1, txparam(0x08)))
        }
    }
    function g() public {
        assembly {
            approve(0, 0, 3)
        }
    }
}
// ====
// EVMVersion: >=bogota
// ----
