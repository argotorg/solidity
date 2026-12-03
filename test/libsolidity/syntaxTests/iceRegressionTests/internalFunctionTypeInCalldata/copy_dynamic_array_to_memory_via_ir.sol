contract C {
	function g(function() internal[] calldata a) internal pure { function() internal[] memory m = a; }
	function t() public pure { g; }
}
// ====
// compileViaYul: true
// ----
// TypeError 4145: (25-57): Internal function types cannot be stored in calldata.
