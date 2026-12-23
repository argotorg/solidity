contract C layout at 2**256 - 2 {
    mapping(uint => uint) m;

    function init() public {
        for (uint i = 0; i < 500; ++i)
            m[i] = i + 1;
    }

    function validate() public {
        for (uint i = 0; i < 500; ++i)
            require(m[i] == i + 1);
    }
}
// ----
// init() ->
// gas irOptimized: 11143697
// gas legacy: 11234245
// gas legacyOptimized: 11165738
// gas ssaCFGOptimized: 11140696
// validate() ->
// gas irOptimized: 1150178
// gas legacy: 1238723
// gas legacyOptimized: 1174216
// gas ssaCFGOptimized: 1148678
