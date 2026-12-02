contract C {
	function g1(function() internal[] calldata a) internal pure { a[0]; }
	function g2(function() internal[2] calldata a) internal pure { a[0]; }
	function g3(function() internal[] calldata a) internal pure { a[0:1][0]; }
	function t() public pure { g1; g2; g3; }
}
// ----
// TypeError 1534: (26-58): Internal function types cannot be stored in calldata.
// TypeError 1534: (97-130): Internal function types cannot be stored in calldata.
// TypeError 1534: (169-201): Internal function types cannot be stored in calldata.
