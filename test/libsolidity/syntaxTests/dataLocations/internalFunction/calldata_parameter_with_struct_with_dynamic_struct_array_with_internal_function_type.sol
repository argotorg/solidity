contract C {
	struct S { function() internal f; }
	struct U { S[] a; }

	function f(U calldata) internal pure {}
}
// ----
// TypeError 4145: (84-94): Internal function types cannot be stored in calldata.
