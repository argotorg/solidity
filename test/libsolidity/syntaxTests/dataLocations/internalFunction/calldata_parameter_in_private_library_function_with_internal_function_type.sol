library L {
	struct S { function() internal f; }

	function g(S calldata) private pure {}
}
// ----
// TypeError 4145: (62-72): Internal function types cannot be stored in calldata.
