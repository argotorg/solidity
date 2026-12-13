contract C {
    function f() public {
        tx.frameindex = 1;
        tx.nonce++;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 4247: (47-60): Expression has to be an lvalue.
// TypeError 4247: (74-82): Expression has to be an lvalue.
