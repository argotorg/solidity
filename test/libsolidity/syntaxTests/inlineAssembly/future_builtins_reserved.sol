contract C {
    function f() external pure {
        assembly {
            let txtrace := 1
            function eventdatacopy() {}
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
// ParserError 5568: (81-88): Cannot use builtin function name "txtrace" as identifier name.
// ParserError 5568: (115-128): Cannot use builtin function name "eventdatacopy" as identifier name.
