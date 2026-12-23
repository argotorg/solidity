contract C layout at 2**256 - 2 {
    uint[] array;

    function init() public {
        for (uint i = 0; i < 500; ++i)
            array.push(i + 1);
    }
    function validate() public {
        for (uint i = 0; i < 500; ++i)
            require(array[i] == i + 1);
    }
    function clear() public {
        for (uint i = 0; i < 500; ++i)
            array.pop();
    }
}
// ----
// init() ->
// gas irOptimized: 11390619
// gas legacy: 11371167
// gas legacyOptimized: 11292160
// gas ssaCFGOptimized: 11387618
// validate() ->
// gas irOptimized: 1233700
// gas legacy: 1291745
// gas legacyOptimized: 1232738
// gas ssaCFGOptimized: 1232200
// clear() ->
// gas irOptimized: 2235183
// gas legacy: 2160419
// gas legacyOptimized: 2161613
// gas ssaCFGOptimized: 2237983
