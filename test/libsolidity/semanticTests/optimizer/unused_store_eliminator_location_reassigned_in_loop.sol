// The first `a[i] = 2` must survive UnusedStoreEliminator: `k` is computed
// from `i` before `i` is incremented in the loop, so that `a[k]` reads the slot written
// by `a[i] = 2`.
contract C {
    uint[24] a;
    bool flag;
    function f() external returns (uint) {
        uint i;
        if (flag) i++;
        uint k = i + 2;
        for (uint j; j < 2; j++) i++;
        a[i] = 2;
        uint r = a[k];
        a[i] = 5;
        return r;
    }
}
// ----
// f() -> 2
