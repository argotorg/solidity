struct S { function() internal f; }

contract C {
	function g() internal pure returns (function(S calldata) internal pure) {}
}
// ----
// TypeError 4145: (96-106): Internal function types cannot be stored in calldata.
