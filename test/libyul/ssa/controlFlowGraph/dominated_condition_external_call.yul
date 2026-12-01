{
    let success := call(gas(), calldataload(0), 0, 0, 0, 0, 32)
    if iszero(success) {
        let pos := mload(64)
        returndatacopy(pos, 0, returndatasize())
        revert(pos, returndatasize())
    }
    let expr := 0
    // success is nonzero here, so this becomes a jump into the body
    if success {
        expr := mload(0)
    }
    sstore(0, expr)
}
// ----
// #0:
//     ; dfs 0..2
//     ; live-in:
//     ; live-out:
//     ; used:
//     v0 = const 0x20
//     v1 = const 0x00
//     v2 = builtin @calldataload v1
//     v3 = builtin @gas
//     v4 = builtin @call v3, v2, v1, v1, v1, v1, v0
//     v5 = builtin @iszero v4
//     v6 = const 0x40
//     branch v5, #1, #2
// #1: preds: #0
//     ; dfs 1..1
//     ; live-in:
//     ; live-out:
//     ; used:
//     v7 = builtin @mload v6
//     v8 = builtin @returndatasize
//     builtin @returndatacopy v7, v1, v8
//     v10 = builtin @returndatasize
//     builtin @revert v7, v10
//     terminated
// #2: preds: #0
//     ; dfs 2..2
//     ; live-in:
//     ; live-out:
//     ; used:
//     v17 = builtin @mload v1
//     builtin @sstore v1, v17
//     main_exit
//
