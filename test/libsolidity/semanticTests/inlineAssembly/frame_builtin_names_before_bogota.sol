contract C {
    function f() external pure returns (uint256 result) {
        assembly {
            function txparam() -> value { value := 1 }
            function frameparam() -> value { value := 2 }
            function framedataload() -> value { value := 3 }
            function framedatacopy() -> value { value := 4 }
            function hasclaim() -> value { value := 5 }
            function approve() -> value { value := 6 }
            function setselfdelegate() -> value { value := 7 }
            result := add(add(txparam(), frameparam()), add(framedataload(), framedatacopy()))
            result := add(result, add(hasclaim(), add(approve(), setselfdelegate())))
        }
    }
}
// ====
// EVMVersion: <bogota
// ----
// f() -> 28
