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
// f() -> 3
