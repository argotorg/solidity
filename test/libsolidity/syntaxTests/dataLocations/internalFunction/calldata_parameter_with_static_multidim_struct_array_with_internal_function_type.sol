contract C {
	struct S { function() internal f; }

	function f(S[2][3] calldata) internal pure {}
}
// ----
// TypeError 4145: (63-79): Internal function types cannot be stored in calldata.
