// SPDX-License-Identifier: GPL-3.0
pragma solidity *;

// C is compiled first and only needs unoptimized IR, while D, which C creates, requests optimized IR.
contract C {
    function f() public { new D(); }
}

contract D {}
