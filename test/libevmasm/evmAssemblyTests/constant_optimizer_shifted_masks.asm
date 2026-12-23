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
// optimizer.shiftedMasks: true
// outputs: Assembly
// ----
// Assembly:
//   shr(0xc0, not(0x00))
//   shr(0x60, not(0x00))
//   shl(0xe0, not(0x00))
//   shl(0xa0, not(0x00))
//   shl(0x40, shr(0xc0, not(0x00)))
//   not(0x00)
//   0xffffff
//   add(shl(0x80, shr(0xc0, not(0x00))), shr(0xc0, not(0x00)))
// stop
//
// sub_0: assembly {
//       0xffffffffffffffff
//       shr(0x60, not(0x00))
//       shl(0xe0, not(0x00))
//       shl(0xa0, not(0x00))
//       0xffffffffffffffff0000000000000000
//       not(0x00)
//       0xffffff
//       0xffffffffffffffff0000000000000000ffffffffffffffff
// }
