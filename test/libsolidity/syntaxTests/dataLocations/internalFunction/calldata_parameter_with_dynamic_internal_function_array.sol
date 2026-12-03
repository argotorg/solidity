contract C {
	function f(function() internal[] calldata) internal pure {}
}
// ----
// TypeError 4145: (25-55): Internal function types cannot be stored in calldata.
