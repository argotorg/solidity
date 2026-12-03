contract C {
	struct S { function() internal f; }

	function f1(S[2][3] calldata) internal pure {}
	function f2(S[2][] calldata) internal pure {}
}
// ----
// TypeError 4145: (64-80): Internal function types cannot be stored in calldata.
