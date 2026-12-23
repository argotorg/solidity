// Creation code, optimised for size
PUSH 0xffffffffffffffff
PUSH 0xffffffffffffffffffffffffffffffffffffffff
PUSH 0xffffffff00000000000000000000000000000000000000000000000000000000
PUSH 0xffffffffffffffffffffffff0000000000000000000000000000000000000000
PUSH 0xffffffffffffffff0000000000000000
PUSH 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff
PUSH 0xffffff
PUSH 0xffffffffffffffff0000000000000000ffffffffffffffff

.sub
    // Runtime code, 200 expected executions
    PUSH 0xffffffffffffffff
    PUSH 0xffffffffffffffffffffffffffffffffffffffff
    PUSH 0xffffffff00000000000000000000000000000000000000000000000000000000
    PUSH 0xffffffffffffffffffffffff0000000000000000000000000000000000000000
    PUSH 0xffffffffffffffff0000000000000000
    PUSH 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff
    PUSH 0xffffff
    PUSH 0xffffffffffffffff0000000000000000ffffffffffffffff
// ====
// EVMVersion: >=shanghai,<amsterdam
// optimizationPreset: none
// optimizer.constantOptimizer: true
// optimizer.shiftedMasks: false
// outputs: Assembly
// ----
// Assembly:
//   sub(shl(0x40, 0x01), 0x01)
//   sub(shl(0xa0, 0x01), 0x01)
//   not(sub(shl(0xe0, 0x01), 0x01))
//   not(sub(shl(0xa0, 0x01), 0x01))
//   0xffffffffffffffff0000000000000000
//   not(0x00)
//   0xffffff
//   0xffffffffffffffff0000000000000000ffffffffffffffff
// stop
//
// sub_0: assembly {
//       0xffffffffffffffff
//       sub(shl(0xa0, 0x01), 0x01)
//       not(sub(shl(0xe0, 0x01), 0x01))
//       not(sub(shl(0xa0, 0x01), 0x01))
//       0xffffffffffffffff0000000000000000
//       not(0x00)
//       0xffffff
//       0xffffffffffffffff0000000000000000ffffffffffffffff
// }
