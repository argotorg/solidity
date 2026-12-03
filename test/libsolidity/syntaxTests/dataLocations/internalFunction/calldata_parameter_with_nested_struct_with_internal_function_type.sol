contract C {
	struct S { function() internal f; }
	struct N { S s; }
	struct K { S[2] a; }

	function f1(N calldata) internal pure {}
	function f2(S[2] calldata) internal pure {}
	function f3(N[] calldata) internal pure {}
	function f4(K calldata) internal pure {}
}
// ----
// TypeError 4145: (105-115): Internal function types cannot be stored in calldata.
