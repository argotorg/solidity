{
    let s := calldataload(0)
    if iszero(s) {
        revert(0, 0)
    }
    // the branch becomes a jump past the body, which is removed
    if iszero(s) {
        sstore(0, 1)
    }
    sstore(1, 1)
}
// ----
// #0:
//     ; dfs 0..2
//     ; live-in:
//     ; live-out:
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v2 = builtin @iszero v1
//     v10 = const 0x01
//     branch v2, #1, #2
// #1: preds: #0
//     ; dfs 1..1
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @revert v0, v0
//     terminated
// #2: preds: #0
//     ; dfs 2..2
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @sstore v10, v10
//     main_exit
//
