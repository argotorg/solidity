// The constructor of T never returns, so the creation code of T does not include its runtime code.
// The size of C is below 256 bytes when only direct subassemblies are counted, but exceeds it due to
// the nested subassembly referenced by type(T).runtimeCode. This happens even without the optimizer.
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
    constructor(uint256 a) payable {
        type(T).runtimeCode;
        assembly {
            // Return the argument as the deployed code.
            mstore(0, a)
            return(0, 32)
        }
    }
}

contract Test {
    function test() public returns (uint256) {
        return uint256(bytes32(address(new C(42)).code));
    }
}
// ----
// test() -> 42
