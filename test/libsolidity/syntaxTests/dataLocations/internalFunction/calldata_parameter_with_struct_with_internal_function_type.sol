contract C {
	struct S { function() internal f; }

	function f(S calldata) internal pure {}
}
// ----
// TypeError 4145: (63-73): Internal function types cannot be stored in calldata.
