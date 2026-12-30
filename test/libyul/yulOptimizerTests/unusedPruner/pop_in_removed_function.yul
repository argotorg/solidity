{
    // The pruner turns `let x := h()` into `pop(h())` and removes `g` in a later round.
    function h() -> r { sstore(0, 1) r := 2 }
    function g() { let x := h() }
    function k() { g() }
}
// ----
// step: unusedPruner
//
// { { } }
