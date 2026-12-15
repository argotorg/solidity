// NOTE: Once Hegota becomes the default EVM version, this is expected to instead report
// 3024: The "..." instruction is only available for Hegota-compatible VMs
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
// EVMVersion: <hegota
// ----
// DeclarationError 4619: (319-326): Function "txparam" not found.
// DeclarationError 8678: (309-329): Variable count for assignment to "sender" does not match number of values (1 vs. 0)
// DeclarationError 4619: (350-360): Function "frameparam" not found.
// DeclarationError 8678: (342-366): Variable count for assignment to "mode" does not match number of values (1 vs. 0)
// DeclarationError 4619: (387-400): Function "framedataload" not found.
// DeclarationError 8678: (379-406): Variable count for assignment to "word" does not match number of values (1 vs. 0)
// DeclarationError 4619: (419-432): Function "framedatacopy" not found.
// DeclarationError 4619: (469-477): Function "hasclaim" not found.
// DeclarationError 8678: (458-501): Variable count for assignment to "claimed" does not match number of values (1 vs. 0)
// DeclarationError 4619: (575-582): Function "approve" not found.
