contract C {
	struct V { function() internal[1] f; }

	function f(V[2] calldata) internal pure {}
}
// ----
// TypeError 1534: (66-79): Internal function types cannot be stored in calldata.
