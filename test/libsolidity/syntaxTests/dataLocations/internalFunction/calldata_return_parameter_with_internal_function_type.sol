contract C {
	struct S { function() internal f; }

	function f() private pure returns (S calldata s) { assembly { s := 0 } }
}
// ----
// TypeError 4145: (87-99): Internal function types cannot be stored in calldata.
