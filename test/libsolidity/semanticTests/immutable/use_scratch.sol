contract C {
	uint256 immutable x;
	uint256 immutable y;
	mapping(uint => uint) public m;
	constructor(uint _a) {
		x = 42;
		y = 23;
		m[_a] = 7;
		new uint[](4);

	}
	function f() public view returns (uint256, uint256) {
		return (x+x,y);
	}
}
// ----
// constructor(): 3 ->
// gas irOptimized: 80980
// gas irOptimized code: 39400
// gas legacy: 88304
// gas legacy code: 109400
// gas legacyOptimized: 81888
// gas legacyOptimized code: 55800
// gas ssaCFGOptimized: 80828
// gas ssaCFGOptimized code: 37800
// f() -> 84, 23
// m(uint256): 3 -> 7
