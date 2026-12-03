// The optimized IR code of C is just below 256 bytes when only direct subassemblies are counted,
// but exceeds it due to the nested subassembly referenced by type(...).runtimeCode.
// The repeated constant is moved to the data section, which is placed after the subassemblies.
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
    constructor() payable {
        bytes memory r = type(T).runtimeCode;
        bytes memory c = type(T).creationCode;
        assembly {
            sstore(0, 0x91b6db00254a6f94b9de03284d7297bce1062b50759abfe4092e53789dc2e70c)
            sstore(mload(add(r, 32)), mload(add(c, 32)))
            // Return the constant as the deployed code.
            mstore(0, 0x91b6db00254a6f94b9de03284d7297bce1062b50759abfe4092e53789dc2e70c)
            return(0, 32)
        }
    }
}

contract Test {
    function test() public returns (bytes32) {
        return bytes32(address(new C()).code);
    }
}
// ----
// test() -> 0x91b6db00254a6f94b9de03284d7297bce1062b50759abfe4092e53789dc2e70c
// gas irOptimized: 98367
// gas irOptimized code: 6400
// gas legacy: 98628
// gas legacy code: 6400
// gas legacyOptimized: 98358
// gas legacyOptimized code: 6400
// gas ssaCFGOptimized: 98385
// gas ssaCFGOptimized code: 6400
