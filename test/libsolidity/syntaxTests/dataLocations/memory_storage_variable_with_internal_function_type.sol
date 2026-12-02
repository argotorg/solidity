contract C {
	struct S { function() internal f; }

	S s;
	function() internal[] a;

	function f(S memory, function() internal[] memory) internal pure {}
	function g() internal view returns (S storage, function() internal[] storage) { return (s, a); }
}
// ----
