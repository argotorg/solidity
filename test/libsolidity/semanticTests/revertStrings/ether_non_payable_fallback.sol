contract C {
	uint public x;
	function f() public { x = 1; }
	fallback() external { x = 2; }
}
// ====
// revertStrings: debug
// ----
// f(), 1 wei -> FAILURE, hex"08c379a0", 0x20, 34, "Ether sent to non-payable functi", "on"
// x(), 1 wei -> FAILURE, hex"08c379a0", 0x20, 34, "Ether sent to non-payable functi", "on"
// (), 1 wei -> FAILURE, hex"08c379a0", 0x20, 34, "Ether sent to non-payable functi", "on"
// (), 1 wei: hex"00" -> FAILURE, hex"08c379a0", 0x20, 34, "Ether sent to non-payable functi", "on"
// (), 1 wei: hex"deadbeef" -> FAILURE, hex"08c379a0", 0x20, 34, "Ether sent to non-payable functi", "on"
// x() -> 0
// f() ->
// x() -> 1
// () ->
// x() -> 2
