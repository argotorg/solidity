contract C {
	struct R { function() internal f; R[] r; }

	function g(R[2] calldata r) internal pure { r[0].f; }
	function t() public pure { g; }
}
// ----
// TypeError 1534: (70-85): Internal function types cannot be stored in calldata.
