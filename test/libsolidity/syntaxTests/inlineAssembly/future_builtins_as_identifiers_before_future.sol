contract C {
    function f() external pure returns (uint256 result) {
        assembly {
            let txtrace := 1
            function eventdatacopy() -> value { value := 2 }
            result := add(txtrace, eventdatacopy())
        }
    }
}
// ====
// EVMVersion: <@future
// ----
// Warning 5470: (106-113): "txtrace" will be promoted to Yul reserved identifier in the future and will not be allowed anymore as an identifier.
// Warning 5470: (131-179): "eventdatacopy" will be promoted to Yul reserved identifier in the future and will not be allowed anymore as an identifier.
