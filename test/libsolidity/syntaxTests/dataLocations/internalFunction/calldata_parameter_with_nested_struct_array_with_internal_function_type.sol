contract C {
	struct S { function() internal f; }
	struct N { S s; }

	function f(N[] calldata) internal pure {}
}
// ----
// TypeError 4145: (82-94): Internal function types cannot be stored in calldata.
