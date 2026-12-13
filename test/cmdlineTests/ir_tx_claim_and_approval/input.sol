// SPDX-License-Identifier: GPL-3.0
pragma solidity >=0.0;
contract C {
    bytes stored;

    function claim(bytes32 key) external view returns (bool) {
        address verifier;
        assembly { verifier := or(0x81a3, shl(160, 1)) }
        return tx.hasclaim(verifier, key, tx.sighash);
    }

    function approveCalldata(bytes calldata data) external { tx.approve(1, data); }
    function approveStorage() external { tx.approve(1, stored); }
    function approveLiteral() external { tx.approve(1, hex"1234"); }
}
