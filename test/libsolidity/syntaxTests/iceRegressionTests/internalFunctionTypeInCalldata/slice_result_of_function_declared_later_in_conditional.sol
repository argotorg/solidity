struct S { function() internal f; }

contract C {
	function g(bool b) internal pure { b ? h()[1:] : h()[2:]; }
	function h() internal pure returns (S[] calldata) {}
}
// ----
// TypeError 4145: (148-160): Internal function types cannot be stored in calldata.
