struct S { function() internal f; }

contract C {
	function g() internal pure { L.h()[1:]; }
}

library L {
	function h() internal pure returns (S[] calldata) {}
}
// ----
// TypeError 4145: (145-157): Internal function types cannot be stored in calldata.
