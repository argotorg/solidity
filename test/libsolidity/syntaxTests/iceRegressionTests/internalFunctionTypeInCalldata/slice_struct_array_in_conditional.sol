struct S { function() internal f; }

contract C {
	function g(S[] calldata s, bool b) internal pure { b ? s[1:] : s[2:]; }
}
// ----
// TypeError 4145: (62-76): Internal function types cannot be stored in calldata.
