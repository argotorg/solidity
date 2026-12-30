{
    let s := calldataload(0)
    if s {
        revert(0, 0)
    }
    // s is zero here: the body of the first if is always executed, the one of the second never
    if iszero(s) {
        sstore(0, 1)
    }
    if s {
        sstore(1, 1)
    }
    sstore(2, 2)
}
// ----
// #0:
//     ; dfs 0..2
//     ; live-in:
//     ; live-out:
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v9 = const 0x01
//     v15 = const 0x02
//     branch v1, #1, #2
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
//     builtin @sstore v0, v9
//     builtin @sstore v15, v15
//     main_exit
//
