struct S { function() internal f; }

contract C {
	function g() internal pure { S[] memory m = h()[1:]; m; }
	function h() internal pure returns (S[] calldata) {}
}
// ----
// TypeError 4145: (146-158): Internal function types cannot be stored in calldata.
