struct S { function() internal f; }

contract C {
	function g() internal pure { h()[1:]; }
	function h() internal pure returns (S[] calldata) {}
}
// ----
// TypeError 4145: (128-140): Internal function types cannot be stored in calldata.
