contract C {
	function g(function() internal[2] calldata a) internal pure { a[0]; }
	function t() public pure { g; }
}
// ----
// TypeError 4145: (25-58): Internal function types cannot be stored in calldata.
