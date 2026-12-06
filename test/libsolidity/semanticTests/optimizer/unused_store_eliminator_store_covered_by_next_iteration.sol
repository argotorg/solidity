// `a[i].v = 7` must survive UnusedStoreEliminator: it is read through `a[i - 1].v`
// in the next iteration, after `delete a[i]` of that iteration, which writes a different slot.
// The slot variable is declared in the loop body, so it has a different value in each iteration.
contract C {
    struct T { uint8 v; }
    T[4] a;
    function f() external returns (uint r) {
        for (uint i = 1; i < 4; i++) {
            delete a[i];
            r = r * 10 + a[i - 1].v;
            if (i == 3) return r;
            a[i].v = 7;
        }
        revert();
    }
}
// ----
// f() -> 77
