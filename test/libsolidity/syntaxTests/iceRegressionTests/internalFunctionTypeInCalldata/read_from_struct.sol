contract C {
	struct S { function() internal f; }

	function g(S calldata s) internal pure { s.f; }
	function t() public pure { g; }
}
// ----
// TypeError 1534: (63-75): Internal function types cannot be stored in calldata.
