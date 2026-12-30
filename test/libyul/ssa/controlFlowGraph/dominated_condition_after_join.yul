{
    let c := calldataload(0)
    if c {
        sstore(0, 1)
    }
    // both paths join here, so c is unknown and the branch stays
    if c {
        sstore(1, 1)
    }
    sstore(2, 2)
}
// ----
// #0:
//     ; dfs 0..4
//     ; live-in:
//     ; live-out: v1[1]
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v2 = const 0x01
//     v8 = const 0x02
//     branch v1, #1, #2
// #1: preds: #0
//     ; dfs 1..4
//     ; live-in: v1[1]
//     ; live-out: v1[1]
//     ; used:
//     builtin @sstore v0, v2
//     jump #2
// #2: preds: #0, #1
//     ; dfs 2..4
//     ; live-in: v1[1]
//     ; live-out:
//     ; used: v1[1]
//     branch v1, #3, #4
// #3: preds: #2
//     ; dfs 3..4
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @sstore v2, v2
//     jump #4
// #4: preds: #2, #3
//     ; dfs 4..4
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @sstore v8, v8
//     main_exit
//
