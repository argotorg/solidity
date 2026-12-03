contract C {
	struct S { function() internal f; }

	function f(S[] calldata) internal pure {}
}
// ----
// TypeError 4145: (63-75): Internal function types cannot be stored in calldata.
