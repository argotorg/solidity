contract C {
    function f() public view returns (uint256 ret) {
        assembly {
            let txparam := sload(0)
            let approve := txparam
            ret := approve
        }
    }
}
// ====
// EVMVersion: >=@future
// ----
// ParserError 5568: (101-108): Cannot use builtin function name "txparam" as identifier name.
// ParserError 5568: (137-144): Cannot use builtin function name "approve" as identifier name.
// ParserError 7104: (148-155): Builtin function "txparam" must be called.
