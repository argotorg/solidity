contract C {
	struct S { function() internal f; }

	function g(S[] calldata a) internal pure { a[0]; }
	function t() public pure { g; }
}
// ----
// TypeError 4145: (63-77): Internal function types cannot be stored in calldata.
