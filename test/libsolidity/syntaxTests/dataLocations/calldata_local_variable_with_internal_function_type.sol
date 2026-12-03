struct S { function() internal f; }

contract C {
	function h() external pure {
		S calldata s;
		assembly { s := 0 }
	}
}
// ----
// TypeError 4145: (82-94): Internal function types cannot be stored in calldata.
