library L {
	struct S { function() internal f; }

	function f(S[2] calldata) internal pure {}
	function g(S calldata) private pure {}
}
// ----
// TypeError 4145: (62-75): Internal function types cannot be stored in calldata.
