contract C {
	function g(function() internal[] calldata a) internal pure { a[0:1][0]; }
	function t() public pure { g; }
}
// ----
// TypeError 4145: (25-57): Internal function types cannot be stored in calldata.
