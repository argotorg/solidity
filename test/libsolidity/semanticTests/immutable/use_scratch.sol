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
// gas irOptimized: 81114
// gas irOptimized code: 41400
// gas legacy: 88244
// gas legacy code: 109400
// gas legacyOptimized: 81858
// gas legacyOptimized code: 55800
// gas ssaCFGOptimized: 80968
// gas ssaCFGOptimized code: 39800
// f() -> 84, 23
// m(uint256): 3 -> 7
