// Sending Ether must revert exactly when the code that is reached is not payable. In particular,
// this has to hold when the callvalue check is done once in the dispatcher because the contract
// has no payable functions at all (including receive and fallback).
contract NoPayable {
	uint public x;
	function f(uint a) public returns (uint) { x = a; return a + 1; }
}
contract NonPayableFallback {
	function f(uint a) public pure returns (uint) { return a + 1; }
	fallback() external {}
}
contract InheritedPayable is NoPayable {
	function g() public payable returns (uint) { return msg.value; }
}
contract PayableReceive {
	function f(uint a) public pure returns (uint) { return a + 1; }
	receive() external payable {}
}
contract PayableFallback {
	function f(uint a) public pure returns (uint) { return a + 1; }
	fallback() external payable {}
}
contract Test {
	address[5] targets = [
		address(new NoPayable()),
		address(new NonPayableFallback()),
		address(new InheritedPayable()),
		address(new PayableReceive()),
		address(new PayableFallback())
	];

	constructor() payable {}

	function send(uint _target, uint _value, bytes memory _data) internal returns (bool success) {
		(success, ) = targets[_target].call{value: _value}(_data);
	}
	function callF(uint _target, uint _value) public returns (bool) {
		return send(_target, _value, abi.encodeCall(NoPayable.f, (3)));
	}
	function callGetter(uint _target, uint _value) public returns (bool) {
		return send(_target, _value, abi.encodeWithSignature("x()"));
	}
	function callG(uint _target, uint _value) public returns (bool) {
		return send(_target, _value, abi.encodeCall(InheritedPayable.g, ()));
	}
	function callUnknown(uint _target, uint _value) public returns (bool) {
		return send(_target, _value, hex"deadbeef");
	}
	function callShort(uint _target, uint _value) public returns (bool) {
		return send(_target, _value, hex"00");
	}
	function callEmpty(uint _target, uint _value) public returns (bool) {
		return send(_target, _value, "");
	}
}
// ----
// constructor(), 100 wei ->
// gas irOptimized: 351527
// gas irOptimized code: 231000
// gas legacy: 398095
// gas legacy code: 676200
// gas legacyOptimized: 358238
// gas legacyOptimized code: 300000
// gas ssaCFGOptimized: 349802
// gas ssaCFGOptimized code: 224000
// callF(uint256,uint256): 0, 0 -> true
// callF(uint256,uint256): 0, 1 -> false
// callGetter(uint256,uint256): 0, 0 -> true
// callGetter(uint256,uint256): 0, 1 -> false
// callUnknown(uint256,uint256): 0, 0 -> false
// callUnknown(uint256,uint256): 0, 1 -> false
// callEmpty(uint256,uint256): 0, 0 -> false
// callEmpty(uint256,uint256): 0, 1 -> false
// callF(uint256,uint256): 1, 0 -> true
// callF(uint256,uint256): 1, 1 -> false
// callUnknown(uint256,uint256): 1, 0 -> true
// callUnknown(uint256,uint256): 1, 1 -> false
// callShort(uint256,uint256): 1, 0 -> true
// callShort(uint256,uint256): 1, 1 -> false
// callEmpty(uint256,uint256): 1, 0 -> true
// callEmpty(uint256,uint256): 1, 1 -> false
// callF(uint256,uint256): 2, 0 -> true
// callF(uint256,uint256): 2, 1 -> false
// callGetter(uint256,uint256): 2, 1 -> false
// callG(uint256,uint256): 2, 1 -> true
// callEmpty(uint256,uint256): 2, 1 -> false
// callF(uint256,uint256): 3, 0 -> true
// callF(uint256,uint256): 3, 1 -> false
// callEmpty(uint256,uint256): 3, 1 -> true
// callUnknown(uint256,uint256): 3, 1 -> false
// callF(uint256,uint256): 4, 0 -> true
// callF(uint256,uint256): 4, 1 -> false
// callUnknown(uint256,uint256): 4, 1 -> true
// callShort(uint256,uint256): 4, 1 -> true
// callEmpty(uint256,uint256): 4, 1 -> true
