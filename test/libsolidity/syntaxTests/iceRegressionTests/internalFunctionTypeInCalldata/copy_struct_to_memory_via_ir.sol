contract C {
	struct S { function() internal f; }

	function g(S calldata s) internal pure { S memory m = s; }
	function t() public pure { g; }
}
// ====
// compileViaYul: true
// ----
// TypeError 4145: (63-75): Internal function types cannot be stored in calldata.
