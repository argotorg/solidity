{
    let x := calldataload(0)
    let y := calldataload(32)
    for {} 1 {} { sstore(x, add(sload(x), y)) }
}
// ----
// #0:
//     ; dfs 0..1
//     ; live-in:
//     ; live-out: v1[2], v3[1]
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v2 = const 0x20
//     v3 = builtin @calldataload v2
//     v4 = const 0x01
//     jump #1
// #1: preds: #0, #1
//     ; back edge from: #1
//     ; dfs 1..1
//     ; live-in: v1[2], v3[1]
//     ; live-out: v1[2], v3[1]
//     ; used:
//     v7 = builtin @sload v1
//     v8 = builtin @add v7, v3
//     builtin @sstore v1, v8
//     jump #1
//
