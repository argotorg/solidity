contract C {
	struct S { function() internal f; }
	S[] st;

	function g(S[] calldata s) internal { st = s; }
	function t() public { g; }
}
// ====
// compileViaYul: true
// ----
// TypeError 4145: (72-86): Internal function types cannot be stored in calldata.
