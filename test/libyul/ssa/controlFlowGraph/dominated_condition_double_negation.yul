{
    let s := calldataload(0)
    if iszero(iszero(s)) {
        revert(0, 0)
    }
    // s is zero here, so neither body is executed
    if s {
        sstore(0, 1)
    }
    if iszero(iszero(s)) {
        sstore(1, 1)
    }
    sstore(2, 2)
}
// ----
// #0:
//     ; dfs 0..2
//     ; live-in:
//     ; live-out: v1[1]
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v2 = builtin @iszero v1
//     v3 = builtin @iszero v2
//     v10 = const 0x01
//     v18 = const 0x02
//     branch v3, #1, #2
// #1: preds: #0
//     ; dfs 1..1
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @revert v0, v0
//     terminated
// #2: preds: #0
//     ; dfs 2..2
//     ; live-in: v1[1]
//     ; live-out:
//     ; used: v1[1]
//     v15 = builtin @iszero v1
//     builtin @sstore v18, v18
//     main_exit
//
