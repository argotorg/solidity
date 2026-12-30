contract C {
	struct S { function() internal f; }
	struct K { S[2] a; }

	function f(K calldata) internal pure {}
}
// ----
// TypeError 4145: (85-95): Internal function types cannot be stored in calldata.
