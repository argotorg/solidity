{
    let c := calldataload(0)
    if calldataload(32) {
        if iszero(c) {
            revert(0, 0)
        }
        sstore(0, 1)
    }
    // c is only known to be nonzero on one of the joined paths, so the branch stays
    if c {
        sstore(1, 1)
    }
    sstore(2, 2)
}
// ----
// #0:
//     ; dfs 0..6
//     ; live-in:
//     ; live-out: v1[2]
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v2 = const 0x20
//     v3 = builtin @calldataload v2
//     v7 = const 0x01
//     v17 = const 0x02
//     branch v3, #1, #2
// #1: preds: #0
//     ; dfs 1..6
//     ; live-in: v1[2]
//     ; live-out: v1[1]
//     ; used: v1[1]
//     v4 = builtin @iszero v1
//     branch v4, #3, #4
// #2: preds: #0, #4
//     ; dfs 4..6
//     ; live-in: v1[1]
//     ; live-out:
//     ; used: v1[1]
//     branch v1, #6, #7
// #3: preds: #1
//     ; dfs 2..2
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @revert v0, v0
//     terminated
// #4: preds: #1
//     ; dfs 3..6
//     ; live-in: v1[1]
//     ; live-out: v1[1]
//     ; used:
//     builtin @sstore v0, v7
//     jump #2
// #6: preds: #2
//     ; dfs 5..6
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @sstore v7, v7
//     jump #7
// #7: preds: #2, #6
//     ; dfs 6..6
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @sstore v17, v17
//     main_exit
//
