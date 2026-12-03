struct S { function() internal f; }

contract C {
	function g() internal pure { h()[1:][0]; }
	function h() internal pure returns (S[] calldata) {}
}
// ----
// TypeError 4145: (131-143): Internal function types cannot be stored in calldata.
