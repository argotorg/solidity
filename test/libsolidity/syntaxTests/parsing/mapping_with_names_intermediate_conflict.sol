contract C {
    mapping(address a => mapping(address b => uint c) b) public m1;
    mapping(address a => mapping(address b => uint c) a) public m2;
    mapping(address a => mapping(address b => uint c) c) public m3;
    mapping(uint a => mapping(uint b => mapping(uint c => uint d) x) x) public m4;
}
// ----
// DeclarationError 1809: (17-69): Conflicting parameter name "b" in mapping.
// DeclarationError 1809: (85-137): Conflicting parameter name "a" in mapping.
// DeclarationError 1809: (153-205): Conflicting parameter name "c" in mapping.
// DeclarationError 1809: (221-288): Conflicting parameter name "x" in mapping.
