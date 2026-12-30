{
    let s := calldataload(0)
    if iszero(s) {
        revert(0, 0)
    }
    let x := 7
    // the branch becomes a jump into the body, so the phi of x after it only receives calldataload(32)
    if s {
        x := calldataload(32)
    }
    sstore(0, x)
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
//     v5 = const 0x07
//     v10 = const 0x20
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
//     v11 = builtin @calldataload v10
//     builtin @sstore v0, v11
//     main_exit
//
