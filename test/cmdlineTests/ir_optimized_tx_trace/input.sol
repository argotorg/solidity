// SPDX-License-Identifier: GPL-3.0
pragma solidity >=0.0;

contract C {
    fallback() external {
        uint256 index = tx.eventcount;
        bytes memory data = tx.eventdata(index);
        bytes32 key = tx.slotkey(index);
        assembly {
            mstore(0, key)
            mstore(32, mload(data))
            return(0, 64)
        }
    }
}
