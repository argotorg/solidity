contract C {
	struct S { function() internal f; }

	function g(function(S[2] calldata) external x) internal pure {}
}
// ----
// TypeError 1534: (72-85): Internal function types cannot be stored in calldata.
// TypeError 2582: (72-85): Internal type cannot be used for external function type.
