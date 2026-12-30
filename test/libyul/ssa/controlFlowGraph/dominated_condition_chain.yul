{
    let a := calldataload(0)
    let b := calldataload(32)
    if iszero(a) {
        revert(0, 0)
    }
    if iszero(b) {
        revert(0, 0)
    }
    // a is known to be nonzero from two branches earlier
    if a {
        sstore(0, b)
    }
    sstore(1, 1)
}
// ----
// #0:
//     ; dfs 0..4
//     ; live-in:
//     ; live-out: v3[2]
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v2 = const 0x20
//     v3 = builtin @calldataload v2
//     v4 = builtin @iszero v1
//     v27 = const 0x01
//     branch v4, #1, #2
// #1: preds: #0
//     ; dfs 1..1
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @revert v0, v0
//     terminated
// #2: preds: #0
//     ; dfs 2..4
//     ; live-in: v3[2]
//     ; live-out: v3[1]
//     ; used: v3[1]
//     v11 = builtin @iszero v3
//     branch v11, #4, #5
// #4: preds: #2
//     ; dfs 3..3
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @revert v0, v0
//     terminated
// #5: preds: #2
//     ; dfs 4..4
//     ; live-in: v3[1]
//     ; live-out:
//     ; used: v3[1]
//     builtin @sstore v0, v3
//     builtin @sstore v27, v27
//     main_exit
//
