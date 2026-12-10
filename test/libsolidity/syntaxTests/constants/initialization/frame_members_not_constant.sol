contract C {
    uint256 constant TX_TYPE = tx.txtype;
    uint256 constant FRAME_MODE = tx.framemode(0);
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 8349: (44-53): Initial value for constant variable has to be runtime constant.
// TypeError 8349: (89-104): Initial value for constant variable has to be runtime constant.
