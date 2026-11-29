{
    sstore(0, calldataload(0))
    revert(0, 0)
    // Only removed by the default cleanup sequence of the IR pipeline.
    sstore(1, 2)
}
