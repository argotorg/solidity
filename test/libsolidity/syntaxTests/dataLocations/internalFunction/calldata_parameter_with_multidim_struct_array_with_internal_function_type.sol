contract C {
	struct S { function() internal f; }

	function f1(S[2][3] calldata) internal pure {}
	function f2(S[2][] calldata) internal pure {}
}
// ----
// TypeError 1534: (64-80): Internal function types cannot be stored in calldata.
// TypeError 1534: (112-127): Internal function types cannot be stored in calldata.
