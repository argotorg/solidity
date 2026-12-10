contract C {
    function f() public view {
        tx.type;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// ParserError 2314: (55-59): Expected identifier but got 'type'
