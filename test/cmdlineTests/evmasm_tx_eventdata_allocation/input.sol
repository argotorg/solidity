// SPDX-License-Identifier: GPL-3.0
pragma solidity >=0.0;
contract C {
    fallback() external {
        bytes memory data = tx.eventdata(0);
        require(data.length == 1);
        bytes memory next = new bytes(1);
        assembly {
            mstore(0, sub(next, data))
            return(0, 32)
        }
    }
}
