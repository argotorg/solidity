// SPDX-License-Identifier: GPL-3.0
pragma solidity >=0.0;

contract C {
    function migrate(address next) external {
        setselfdelegate(next);
    }

    function migrateAsm(address next) external {
        assembly { setselfdelegate(next) }
    }
}
