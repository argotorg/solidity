// The optimized IR code of C is just below 256 bytes when only direct subassemblies are counted,
// but exceeds it due to the nested subassembly referenced by type(...).runtimeCode.
contract T1 {
    constructor() payable {}
    fallback() external payable {
        revert();
    }
}

contract T2 {
    constructor() payable {}
    fallback() external payable {
        assembly {
            sstore(0, 0xa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            sstore(1, 0xa1bcbcbcbcbcbcbcbcbcbcbc)
        }
    }
}

contract C {
    bytes32 h;
    fallback() external payable {
        h = keccak256(type(T1).runtimeCode)
            ^ keccak256(type(T2).runtimeCode)
            ^ keccak256(type(T2).creationCode);
    }
}

contract Test {
    bytes32 h;
    function test() public returns (bool) {
        // Delegatecall lets us read the result without adding any code to C.
        (bool success,) = address(new C()).delegatecall("");
        require(success);
        return h == address(new T1()).codehash
            ^ address(new T2()).codehash
            ^ keccak256(type(T2).creationCode);
    }
}
// ====
// EVMVersion: >=constantinople
// ----
// test() -> true
// gas irOptimized: 141230
// gas irOptimized code: 55000
// gas legacy: 141525
// gas legacy code: 63400
// gas legacyOptimized: 141235
// gas legacyOptimized code: 62000
// gas ssaCFGOptimized: 141257
// gas ssaCFGOptimized code: 55200
