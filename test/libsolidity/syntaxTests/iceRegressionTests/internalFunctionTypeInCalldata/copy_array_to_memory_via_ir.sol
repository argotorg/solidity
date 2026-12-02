contract C {
	function g1(function() internal[] calldata a) internal pure { function() internal[] memory m = a; }
	function g2(function() internal[2] calldata a) internal pure { function() internal[2] memory m = a; }
	function t() public pure { g1; g2; }
}
// ====
// compileViaYul: true
// ----
// TypeError 1534: (26-58): Internal function types cannot be stored in calldata.
// TypeError 1534: (127-160): Internal function types cannot be stored in calldata.
