{
    let c := calldataload(0)
    for {} c {} {
        // the loop condition decides this branch
        if c {
            sstore(0, 1)
        }
        if calldataload(32) {
            break
        }
    }
    sstore(1, 1)
}
// ----
// #0:
//     ; dfs 0..5
//     ; live-in:
//     ; live-out: v1[1]
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v3 = const 0x01
//     v5 = const 0x20
//     jump #1
// #1: preds: #0, #8
//     ; back edge from: #8
//     ; dfs 1..5
//     ; live-in: v1[1]
//     ; live-out: v1[1]
//     ; used:
//     branch v1, #2, #4
// #2: preds: #1
//     ; dfs 2..5
//     ; live-in: v1[1]
//     ; live-out: v1[1]
//     ; used:
//     builtin @sstore v0, v3
//     v6 = builtin @calldataload v5
//     branch v6, #7, #8
// #4: preds: #1, #7
//     ; dfs 4..4
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @sstore v3, v3
//     main_exit
// #7: preds: #2
//     ; dfs 3..4
//     ; live-in:
//     ; live-out:
//     ; used:
//     jump #4
// #8: preds: #2
//     ; dfs 5..5
//     ; live-in: v1[1]
//     ; live-out: v1[1]
//     ; used:
//     jump #1
//
