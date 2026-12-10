// SPDX-License-Identifier: GPL-3.0
pragma solidity >=0.0;

contract C {
    fallback() external payable {
        uint256 index = tx.framemode(tx.frameindex);
        address verifier = tx.sender;
        if (tx.hasclaim(verifier, tx.framedataword(index, 0), tx.sighash)) {
            tx.approve(1);
        }
        tx.approve(2, tx.framedata(index));
    }
}
