contract C {
	struct S { function() internal f; }

	function g(function(S[2] calldata) external x) internal pure {}
}
// ----
// TypeError 4145: (72-85): Internal function types cannot be stored in calldata.
