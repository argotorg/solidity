// The constructor of T never returns, so the creation code of T does not include its runtime code.
// The size of C is below 256 bytes when only direct subassemblies are counted. The runtime code of T,
// referenced by type(T).runtimeCode, is larger than 256 bytes on its own, so the real size of C always
// exceeds that limit, no matter how well the code is optimized.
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
    constructor(uint256 a) payable {
        bytes memory t = type(T).runtimeCode;
        assembly {
            // Use the code of T so that it cannot be optimized out.
            sstore(0, mload(add(t, 32)))
            // Return the argument as the deployed code.
            mstore(0, a)
            return(0, 32)
        }
    }
}

contract Test {
    function test() public returns (bool) {
        return uint256(bytes32(address(new C(42)).code)) == 42;
    }
}
// ====
// compileViaSSACFG: false
// compileViaYul: true
// ----
// test() -> false
