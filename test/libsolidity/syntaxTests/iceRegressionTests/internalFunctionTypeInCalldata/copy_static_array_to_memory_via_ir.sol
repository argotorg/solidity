contract C {
	function g(function() internal[2] calldata a) internal pure { function() internal[2] memory m = a; }
	function t() public pure { g; }
}
// ====
// compileViaYul: true
// ----
// TypeError 4145: (25-58): Internal function types cannot be stored in calldata.
