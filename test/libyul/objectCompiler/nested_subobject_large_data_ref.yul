// The creation code of "T" does not include "T_deployed", so the size of "C" is below 256 bytes when only
// direct subobjects are counted. The nested "T_deployed" pushes the data past that limit.
/// @use-src 0:"source"
object "C" {
    code {
        datacopy(0, dataoffset("T.T_deployed"), datasize("T.T_deployed"))
        datacopy(0, dataoffset("data1"), datasize("data1"))
        sstore(0, mload(0))
    }
    data "data1" "Hello, World!"
    /// @use-src 0:"source"
    object "T" {
        code { revert(0, 0) }
        /// @use-src 0:"source"
        object "T_deployed" {
            code {
                sstore(0, 0xa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
                sstore(1, 0xa1bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
                sstore(2, 0xa2bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
                sstore(3, 0xa3bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
                sstore(4, 0xa4bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
                sstore(5, 0xa5bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
                sstore(6, 0xa6bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
            }
        }
    }
}
// ====
// EVMVersion: >=shanghai
// ----
// Assembly:
//   codecopy(0x00, dataOffset(sub_0.sub_0), dataSize(sub_0.sub_0))
//   codecopy(0x00, data_acaf3289d7b601cbd114fb36c4d29c85bbfd5e133f14cb355c3fd8d99367964f, 0x0d)
//   sstore(0x00, mload(0x00))
//   stop
// stop
// data_acaf3289d7b601cbd114fb36c4d29c85bbfd5e133f14cb355c3fd8d99367964f 48656c6c6f2c20576f726c6421
//
// sub_0: assembly {
//       0x00
//       dup1
//       revert
//     stop
//
//     sub_0: assembly {
//           sstore(0x00, 0xa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
//           sstore(0x01, 0xa1bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
//           sstore(0x02, 0xa2bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
//           sstore(0x03, 0xa3bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
//           sstore(0x04, 0xa4bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
//           sstore(0x05, 0xa5bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
//           sstore(0x06, 0xa6bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc)
//           stop
//     }
// }
// Bytecode: 60fc6100145f39600d6101105f395f515f5500fe7fa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc5f557fa1bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6001557fa2bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6002557fa3bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6003557fa4bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6004557fa5bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6005557fa6bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6006550048656c6c6f2c20576f726c6421
// Opcodes: PUSH1 0xFC PUSH2 0x14 PUSH0 CODECOPY PUSH1 0xD PUSH2 0x110 PUSH0 CODECOPY PUSH0 MLOAD PUSH0 SSTORE STOP INVALID PUSH32 0xA0BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH0 SSTORE PUSH32 0xA1BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x1 SSTORE PUSH32 0xA2BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x2 SSTORE PUSH32 0xA3BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x3 SSTORE PUSH32 0xA4BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x4 SSTORE PUSH32 0xA5BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x5 SSTORE PUSH32 0xA6BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x6 SSTORE STOP BASEFEE PUSH6 0x6C6C6F2C2057 PUSH16 0x726C6421000000000000000000000000
// SourceMappings: :::-:0;;;;;;;;;;;;
