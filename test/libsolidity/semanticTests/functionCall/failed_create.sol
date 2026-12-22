contract D { constructor() payable {} }
contract C {
	uint public x;
	constructor() payable {}
	function f(uint amount) public {
		x++;
		(new D){value: amount, salt: bytes32(x)}();
	}
	function stack(uint depth) public payable {
		if (depth > 0)
			this.stack(depth - 1);
		else
			f(0);
	}
}
// ====
// EVMVersion: >=constantinople
// ----
// constructor(), 20 wei
// gas irOptimized: 59534
// gas irOptimized code: 79400
// gas legacy: 64516
// gas legacy code: 145400
// gas legacyOptimized: 60473
// gas legacyOptimized code: 91200
// gas ssaCFGOptimized: 58587
// gas ssaCFGOptimized code: 67800
// f(uint256): 20 ->
// x() -> 1
// f(uint256): 20 -> FAILURE
// x() -> 1
// stack(uint256): 1023 -> FAILURE
// gas irOptimized: 235814
// gas legacy: 403919
// gas legacyOptimized: 277814
// gas ssaCFGOptimized: 234963
// x() -> 1
// stack(uint256): 10 ->
// x() -> 2
