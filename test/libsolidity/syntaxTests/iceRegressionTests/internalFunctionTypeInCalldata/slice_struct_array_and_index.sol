struct S { function() internal f; }

contract C {
	function g(S[] calldata s) internal pure { s[1:][0]; }
}
// ----
// TypeError 4145: (62-76): Internal function types cannot be stored in calldata.
