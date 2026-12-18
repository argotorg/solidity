// The creation code of "T" does not include "T_deployed", so the size of "C" is below 256 bytes when only
// direct subobjects are counted. The nested "T_deployed" pushes the data past that limit.
object "C" {
    code {
        datacopy(0, dataoffset("T.T_deployed"), datasize("T.T_deployed"))
        datacopy(0, dataoffset("data1"), datasize("data1"))
        sstore(0, mload(0))
    }
    data "data1" "Hello, World!"
    object "T" {
        code { revert(0, 0) }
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
//     /* "source":86:110   */
//   dataSize(sub_0.sub_0)
//     /* "source":58:84   */
//   dataOffset(sub_0.sub_0)
//     /* "source":55:56   */
//   0x00
//     /* "source":46:111   */
//   codecopy
//     /* "source":157:174   */
//   0x0d
//     /* "source":136:155   */
//   data_acaf3289d7b601cbd114fb36c4d29c85bbfd5e133f14cb355c3fd8d99367964f
//     /* "source":133:134   */
//   0x00
//     /* "source":124:175   */
//   codecopy
//     /* "source":204:205   */
//   0x00
//     /* "source":198:206   */
//   mload
//     /* "source":195:196   */
//   0x00
//     /* "source":188:207   */
//   sstore
//     /* "source":22:223   */
//   stop
// stop
// data_acaf3289d7b601cbd114fb36c4d29c85bbfd5e133f14cb355c3fd8d99367964f 48656c6c6f2c20576f726c6421
//
// sub_0: assembly {
//         /* "source":317:318   */
//       0x00
//         /* "source":307:319   */
//       dup1
//       revert
//     stop
//
//     sub_0: assembly {
//             /* "source":421:487   */
//           0xa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc
//             /* "source":418:419   */
//           0x00
//             /* "source":411:488   */
//           sstore
//             /* "source":519:585   */
//           0xa1bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc
//             /* "source":516:517   */
//           0x01
//             /* "source":509:586   */
//           sstore
//             /* "source":617:683   */
//           0xa2bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc
//             /* "source":614:615   */
//           0x02
//             /* "source":607:684   */
//           sstore
//             /* "source":715:781   */
//           0xa3bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc
//             /* "source":712:713   */
//           0x03
//             /* "source":705:782   */
//           sstore
//             /* "source":813:879   */
//           0xa4bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc
//             /* "source":810:811   */
//           0x04
//             /* "source":803:880   */
//           sstore
//             /* "source":911:977   */
//           0xa5bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc
//             /* "source":908:909   */
//           0x05
//             /* "source":901:978   */
//           sstore
//             /* "source":1009:1075   */
//           0xa6bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc
//             /* "source":1006:1007   */
//           0x06
//             /* "source":999:1076   */
//           sstore
//             /* "source":371:1108   */
//           stop
//     }
// }
// Bytecode: 60fc6100145f39600d6101105f395f515f5500fe7fa0bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc5f557fa1bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6001557fa2bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6002557fa3bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6003557fa4bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6004557fa5bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6005557fa6bcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbcbc6006550048656c6c6f2c20576f726c6421
// Opcodes: PUSH1 0xFC PUSH2 0x14 PUSH0 CODECOPY PUSH1 0xD PUSH2 0x110 PUSH0 CODECOPY PUSH0 MLOAD PUSH0 SSTORE STOP INVALID PUSH32 0xA0BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH0 SSTORE PUSH32 0xA1BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x1 SSTORE PUSH32 0xA2BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x2 SSTORE PUSH32 0xA3BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x3 SSTORE PUSH32 0xA4BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x4 SSTORE PUSH32 0xA5BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x5 SSTORE PUSH32 0xA6BCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBCBC PUSH1 0x6 SSTORE STOP BASEFEE PUSH6 0x6C6C6F2C2057 PUSH16 0x726C6421000000000000000000000000
// SourceMappings: 86:24:0:-:0;58:26;55:1;46:65;157:17;136:19;133:1;124:51;204:1;198:8;195:1;188:19;22:201
