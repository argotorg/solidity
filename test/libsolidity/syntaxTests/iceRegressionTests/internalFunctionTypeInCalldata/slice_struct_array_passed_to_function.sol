struct S { function() internal f; }

contract C {
	function g(S[] calldata s) internal pure { h(s[1:]); }
	function h(S[] calldata) internal pure {}
}
// ----
// TypeError 4145: (62-76): Internal function types cannot be stored in calldata.
