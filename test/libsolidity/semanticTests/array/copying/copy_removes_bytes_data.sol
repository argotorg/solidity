
contract c {
    function set() public returns (bool) { data1 = msg.data; return true; }
    function reset() public returns (bool) { data1 = data2; return true; }
    bytes data1;
    bytes data2;
}
// ----
// set(): 1, 2, 3, 4, 5 -> true
// gas irOptimized: 177312
// gas legacy: 177953
// gas legacyOptimized: 177551
// gas ssaCFGOptimized: 177333
// storageEmpty -> 0
// reset() -> true
// gas irOptimized: 47316
// storageEmpty -> 1
