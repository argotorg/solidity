contract C {
    function f() public pure returns (uint256 ret) {
        assembly {
            let approve := 1
            function hasclaim() -> r { r := 3 }
            ret := add(approve, hasclaim())
        }
    }
}
// ====
// EVMVersion: >=bogota
// ----
// ParserError 5568: (101-108): Cannot use builtin function name "approve" as identifier name.
// ParserError 5568: (135-143): Cannot use builtin function name "hasclaim" as identifier name.
// ParserError 7104: (185-192): Builtin function "approve" must be called.
