contract C {
	struct S { function() internal f; }
	struct T { uint x; function() internal[] a; }
	struct U { S[] a; }

	function f1(S calldata) internal pure {}
	function f2(function() internal[] calldata) internal pure {}
	function f3(function() internal[2] calldata) internal pure {}
	function f4(function() internal[2][] calldata) internal pure {}
	function f5(S[] calldata) internal pure {}
	function f6(T calldata) internal pure {}
	function f7(U calldata) internal pure {}
	function f8(S calldata s) private pure returns (S calldata) { return s; }
}
// ----
// TypeError 4145: (132-142): Internal function types cannot be stored in calldata.
