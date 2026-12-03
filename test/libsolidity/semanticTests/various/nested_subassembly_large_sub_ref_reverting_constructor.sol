// The constructors never return, so the creation code of S and T does not include their runtime code.
// The size of C is below 256 bytes when only direct subassemblies are counted, but exceeds it due to
// the nested subassemblies referenced by type(...).runtimeCode. This happens even without the optimizer.
contract S {
    constructor() payable { revert(); }
    fallback() external payable {}
}

contract T {
    constructor() payable { revert(); }
    fallback() external payable {
        assembly {
            sstore(0, 0xa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(1, 0xa1bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(2, 0xa2bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(3, 0xa3bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(4, 0xa4bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
        }
    }
}

contract C {
    fallback() external payable {
        bytes memory s = type(S).runtimeCode;
        type(T).runtimeCode;
        assembly {
            return(add(s, 32), mload(s))
        }
    }
}

contract Test {
    function test() public returns (bool) {
        (bool success, bytes memory code) = address(new C()).call("");
        require(success);
        return keccak256(code) == keccak256(type(S).runtimeCode);
    }
}
// ----
// test() -> true
// gas irOptimized: 54400
// gas irOptimized code: 59000
// gas legacy: 54678
// gas legacy code: 60000
// gas legacyOptimized: 54356
// gas legacyOptimized code: 58400
// gas ssaCFGOptimized: 54439
// gas ssaCFGOptimized code: 59000
