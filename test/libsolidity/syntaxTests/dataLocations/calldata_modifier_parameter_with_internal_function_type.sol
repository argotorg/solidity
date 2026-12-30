struct S { function() internal f; }

contract C {
	modifier m(S calldata) { _; }
}
// ----
// TypeError 4145: (62-72): Internal function types cannot be stored in calldata.
