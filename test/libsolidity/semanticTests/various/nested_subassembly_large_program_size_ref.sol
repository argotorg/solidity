// The optimized IR code of C is just below 256 bytes when only direct subassemblies are counted,
// but exceeds it due to the nested subassembly referenced by type(...).runtimeCode.
contract T {
    constructor() payable {}
    fallback() external payable {
        assembly {
            sstore(0, 0xa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(1, 0xa1bcbcbcbcbcbcbcbcbcbcbc)
        }
    }
}

contract C {
    constructor(uint256 a) payable {
        bytes memory r = type(T).runtimeCode;
        bytes memory c = type(T).creationCode;
        assembly {
            sstore(0, xor(mload(add(r, 32)), mload(add(c, 32))))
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
