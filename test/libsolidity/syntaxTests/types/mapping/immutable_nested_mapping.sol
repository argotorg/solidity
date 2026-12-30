struct S {
    mapping(uint => uint) m;
}
contract C {
    mapping(uint => uint)[2] immutable a;
    S[2] immutable b;
    S[] immutable c;
}
// ----
// TypeError 6377: (59-95): Immutable variables cannot have a non-value type.
// TypeError 6377: (101-117): Immutable variables cannot have a non-value type.
// TypeError 6377: (123-138): Immutable variables cannot have a non-value type.
