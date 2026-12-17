// NOTE: Once these opcodes are available in the default EVM version, this is expected to instead report
// 3024: The "..." instruction is only available for @future-compatible VMs
contract C {
    function f() public view returns (uint256 sender, uint256 mode, uint256 word, uint256 claimed) {
        assembly {
            sender := txparam(2)
            mode := frameparam(1, 0)
            word := framedataload(0, 1)
            framedatacopy(0, 0, 32, 1)
            claimed := hasclaim(sender, mload(0), word)
        }
    }
    function g() public {
        assembly {
            approve(0, 0, 3)
        }
    }
}
// ====
// EVMVersion: <@future
// ----
// DeclarationError 4619: (336-343): Function "txparam" not found.
// DeclarationError 8678: (326-346): Variable count for assignment to "sender" does not match number of values (1 vs. 0)
// DeclarationError 4619: (367-377): Function "frameparam" not found.
// DeclarationError 8678: (359-383): Variable count for assignment to "mode" does not match number of values (1 vs. 0)
// DeclarationError 4619: (404-417): Function "framedataload" not found.
// DeclarationError 8678: (396-423): Variable count for assignment to "word" does not match number of values (1 vs. 0)
// DeclarationError 4619: (436-449): Function "framedatacopy" not found.
// DeclarationError 4619: (486-494): Function "hasclaim" not found.
// DeclarationError 8678: (475-518): Variable count for assignment to "claimed" does not match number of values (1 vs. 0)
// DeclarationError 4619: (592-599): Function "approve" not found.
