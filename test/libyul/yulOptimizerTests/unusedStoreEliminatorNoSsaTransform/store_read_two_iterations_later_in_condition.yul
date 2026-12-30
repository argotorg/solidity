{
    let x := 1000
    // mstore(x, 7) in iteration k is read in the condition before iteration k + 2,
    // so it must not be removed.
    // The read in the condition has a nested call as its argument and x is reassigned, so
    // neither the read nor the store has a tracked offset and the store is kept regardless
    // of the analysis.
    for { } mload(add(x, 64)) { mstore(x, 7) } {
        x := sub(x, 64)
    }
}
// ----
// step: unusedStoreEliminatorNoSsaTransform
//
// {
//     let x := 1000
//     for { } mload(add(x, 64)) { mstore(x, 7) }
//     { x := sub(x, 64) }
// }
