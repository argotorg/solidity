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
// TypeError 4145: (51-61): Internal function types cannot be stored in calldata.
