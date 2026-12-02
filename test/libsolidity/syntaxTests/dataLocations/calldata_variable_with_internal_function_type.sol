struct S { function() internal f; }

function free(S calldata) pure {}

contract C {
	modifier m(S calldata) { _; }

	function g() internal pure returns (function(S calldata) internal pure) {}

	function h() external pure {
		S calldata s;
		assembly { s := 0 }
	}
}
// ----
// TypeError 1534: (51-61): Internal function types cannot be stored in calldata.
// TypeError 1534: (97-107): Internal function types cannot be stored in calldata.
// TypeError 1534: (163-173): Internal function types cannot be stored in calldata.
// TypeError 1534: (226-238): Internal function types cannot be stored in calldata.
