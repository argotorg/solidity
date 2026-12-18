contract C {
    function f() external view returns (uint256 a, uint256 b, uint256 c, uint256 d) {
        assembly {
            a := txparam(2)
            b := frameparam(1, 0)
            c := framedataload(0, 1)
            framedatacopy(0, 0, 32, 1)
            d := hasclaim(a, b, c)
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
