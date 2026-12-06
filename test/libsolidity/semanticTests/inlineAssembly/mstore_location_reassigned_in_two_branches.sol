// From a bug report: `readAt` is derived from `ptr` between two branches that both move `ptr`.
// When `flag` is set, `ptr` equals `readAt` at the mstore, so the mstore must not be removed.
contract C {
    function f(uint256, uint256) external {
        assembly {
            let flag := calldataload(4)
            let val := calldataload(0x24)
            let ptr := mload(0x40)
            if flag { ptr := add(ptr, 0x20) }
            let readAt := add(ptr, 0x20)
            if flag { ptr := add(ptr, 0x20) }
            mstore(ptr, val)
            sstore(0, mload(readAt))
            stop()
        }
    }

    function get() external view returns (uint256 r) {
        assembly { r := sload(0) }
    }
}
// ----
// f(uint256,uint256): 1, 0x1234 ->
// get() -> 0x1234
// f(uint256,uint256): 0, 0x5678 ->
// get() -> 0
