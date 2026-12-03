struct S { function() internal f; }

contract C {
	function g() internal pure { h()[1:]; }
}

function h() pure returns (S[] calldata) {}
// ----
// TypeError 4145: (121-133): Internal function types cannot be stored in calldata.
