contract C {
	function c1() public pure {
		bytes32 k1 = keccak256("1");
		bytes32 k2 = keccak256("1");
		assert(k1 == k2);
	}

	function c2() public pure {
		bytes32 s1 = sha256("10");
		bytes32 s2 = sha256("10");
		assert(s1 == s2);
	}

	function c3() public pure {
		bytes32 r1 = ripemd160("100");
		bytes32 r2 = ripemd160("100");
		assert(r1 == r2);
	}

	function c4() public pure {
		address e1 = ecrecover("a", 1, hex"bb", unicode"c");
		address e2 = ecrecover("a", 1, hex"bb", unicode"c");
		assert(e1 == e2);
	}
}
// ====
// SMTEngine: chc
// ----
// Info 5117: (402-411): Due to security concerns, ECRecover precompile will be deprecated at some point in the future, and its use is thus discouraged.
// Info 5117: (457-466): Due to security concerns, ECRecover precompile will be deprecated at some point in the future, and its use is thus discouraged.
// Info 1391: CHC: 4 verification condition(s) proved safe! Enable the model checker option "show proved safe" to see all of them.
