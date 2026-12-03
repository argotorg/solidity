contract C {
	struct S { function() internal f; }

	function f(S calldata s) private pure returns (S calldata) { return s; }
}
// ----
// TypeError 4145: (63-75): Internal function types cannot be stored in calldata.
