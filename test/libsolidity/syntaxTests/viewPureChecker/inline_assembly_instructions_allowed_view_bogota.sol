contract C {
    function f() public view {
        assembly {
            pop(txparam(0))
            pop(frameparam(0, 0))
            pop(framedataload(0, 0))
            framedatacopy(0, 0, 0, 0)
            pop(hasclaim(0, 0, 0))
        }
    }
}
// ====
// EVMVersion: >=bogota
// ----
