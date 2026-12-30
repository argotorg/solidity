{
    let x := calldataload(0)
    if iszero(x) {
        revert(0, 0)
    }
    for {} 1 {} {
        // x is a phi of the loop, not the value known to be nonzero before it, so the branch stays
        if x {
            sstore(0, x)
        }
        x := calldataload(x)
        if calldataload(32) {
            break
        }
    }
    sstore(1, 1)
}
// ----
// #0:
//     ; dfs 0..7
//     ; live-in:
//     ; live-out: v1[1]
//     ; used:
//     v0 = const 0x00
//     v1 = builtin @calldataload v0
//     v2 = builtin @iszero v1
//     v5 = const 0x01
//     v12 = const 0x20
//     branch v2, #1, #2
// #1: preds: #0
//     ; dfs 1..1
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @revert v0, v0
//     terminated
// #2: preds: #0
//     ; dfs 2..7
//     ; live-in: v1[1]
//     ; live-out: ^phi6[1]
//     ; used: v1[1]
//     upsilon v1 -> ^v6
//     jump #4
// #4: preds: #2, #11
//     ; back edge from: #11
//     ; dfs 3..7
//     ; live-in: ^phi6[1]
//     ; live-out: phi6[2]
//     ; used: ^phi6[1]
//     v6 = phi
//     branch v6, #8, #9
// #8: preds: #4
//     ; dfs 4..7
//     ; live-in: phi6[2]
//     ; live-out: phi6[1]
//     ; used: phi6[1]
//     builtin @sstore v0, v6
//     jump #9
// #9: preds: #4, #8
//     ; dfs 5..7
//     ; live-in: phi6[1]
//     ; live-out: v11[1]
//     ; used: phi6[1]
//     v11 = builtin @calldataload v6
//     v13 = builtin @calldataload v12
//     branch v13, #10, #11
// #10: preds: #9
//     ; dfs 6..6
//     ; live-in:
//     ; live-out:
//     ; used:
//     builtin @sstore v5, v5
//     main_exit
// #11: preds: #9
//     ; dfs 7..7
//     ; live-in: v11[1]
//     ; live-out: ^phi6[1]
//     ; used: v11[1]
//     upsilon v11 -> ^v6
//     jump #4
//
