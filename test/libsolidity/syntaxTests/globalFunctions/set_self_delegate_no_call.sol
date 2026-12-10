contract C
{
    function f() public pure {
        setselfdelegate;
    }
}
// ====
// EVMVersion: >=bogota
// ----
// Warning 6133: (52-67): Statement has no effect.
