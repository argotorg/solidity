contract C {
    function readEvent() external view returns (bytes memory) {
        return tx.eventdata(0);
    }
}
// ====
// EVMVersion: >=@future
// SMTEngine: chc
// ----
// Warning 4588: (92-107): Assertion checker does not yet implement this type of function call.
