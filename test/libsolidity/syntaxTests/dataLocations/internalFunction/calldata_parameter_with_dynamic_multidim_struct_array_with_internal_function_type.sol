contract C {
	struct S { function() internal f; }

	function f(S[2][] calldata) internal pure {}
}
// ----
// TypeError 4145: (63-78): Internal function types cannot be stored in calldata.
