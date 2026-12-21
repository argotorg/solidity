// The constructors never return, so the creation code of S and T does not include their runtime code.
// The size of C is below 256 bytes when only direct subassemblies are counted. The runtime code of T is
// larger than 256 bytes on its own and is placed before the runtime code of S, so the offset of the latter
// always exceeds that limit, no matter how well the code is optimized.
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
            sstore(5, 0xa5bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(6, 0xa6bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(7, 0xa7bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(8, 0xa8bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
        }
    }
}

contract C {
    fallback() external payable {
        bytes memory s = type(S).runtimeCode;
        bytes memory t = type(T).runtimeCode;
        assembly {
            // Use the code of T so that it cannot be optimized out.
            sstore(0, mload(add(t, 32)))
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
// gas irOptimized: 76594
// gas irOptimized code: 88600
// gas legacy: 76897
// gas legacy code: 90800
// gas legacyOptimized: 76578
// gas legacyOptimized code: 90200
// gas ssaCFGOptimized: 76633
// gas ssaCFGOptimized code: 88800
