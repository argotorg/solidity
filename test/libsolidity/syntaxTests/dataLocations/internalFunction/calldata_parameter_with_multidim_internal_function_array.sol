contract C {
	function f(function() internal[2][] calldata) internal pure {}
}
// ----
// TypeError 4145: (25-58): Internal function types cannot be stored in calldata.
