contract C {
	struct T { uint x; function() internal[] a; }

	function f(T calldata) internal pure {}
}
// ----
// TypeError 4145: (73-83): Internal function types cannot be stored in calldata.
