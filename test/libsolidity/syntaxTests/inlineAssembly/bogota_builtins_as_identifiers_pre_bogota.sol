contract C {
    function f() public pure returns (uint256 ret) {
        assembly {
            let approve := 1
            let txparam := 2
            function hasclaim() -> r { r := 3 }
            function txtrace() -> r { r := 4 }
            function setselfdelegate() -> s { s := 5 }
            ret := add(add(approve, txparam), add(hasclaim(), add(txtrace(), setselfdelegate())))
        }
    }
}
// ====
// EVMVersion: <bogota
// ----
// Warning 5470: (101-108): "approve" will be promoted to Yul reserved identifier in the future and will not be allowed anymore as an identifier.
// Warning 5470: (130-137): "txparam" will be promoted to Yul reserved identifier in the future and will not be allowed anymore as an identifier.
// Warning 5470: (155-190): "hasclaim" will be promoted to Yul reserved identifier in the future and will not be allowed anymore as an identifier.
// Warning 5470: (203-237): "txtrace" will be promoted to Yul reserved identifier in the future and will not be allowed anymore as an identifier.
// Warning 5470: (250-292): "setselfdelegate" will be promoted to Yul reserved identifier in the future and will not be allowed anymore as an identifier.
