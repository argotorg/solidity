object "a" {
    code {
        let sender := txparam(2)
        let mode := frameparam(1, 0)
        let word := framedataload(0, 1)
        framedatacopy(0, 0, 32, 1)
        if hasclaim(sender, mode, word) { approve(0, 0, 3) }
    }
}
// ====
// EVMVersion: >=@future
// ----
// Assembly:
//     /* "source":68:69   */
//   0x02
//     /* "source":60:70   */
//   txparam
//     /* "source":109:110   */
//   0x00
//     /* "source":106:107   */
//   0x01
//     /* "source":95:111   */
//   frameparam
//     /* "source":153:154   */
//   0x01
//     /* "source":150:151   */
//   0x00
//     /* "source":136:155   */
//   framedataload
//     /* "source":168:194   */
//   swap2
//     /* "source":192:193   */
//   0x01
//     /* "source":188:190   */
//   0x20
//     /* "source":185:186   */
//   0x00
//     /* "source":168:194   */
//   dup1
//   framedatacopy
//     /* "source":210:238   */
//   hasclaim
//     /* "source":207:259   */
//   tag_1
//   jumpi
//     /* "source":22:275   */
//   stop
//     /* "source":239:259   */
// tag_1:
//     /* "source":255:256   */
//   0x03
//     /* "source":252:253   */
//   0x00
//     /* "source":241:257   */
//   dup1
//   approve
// Bytecode: 6002b05f6001b360015fb191600160205f80b2b4601857005b60035f80aa
// Opcodes: PUSH1 0x2 TXPARAM PUSH0 PUSH1 0x1 FRAMEPARAM PUSH1 0x1 PUSH0 FRAMEDATALOAD SWAP2 PUSH1 0x1 PUSH1 0x20 PUSH0 DUP1 FRAMEDATACOPY HASCLAIM PUSH1 0x18 JUMPI STOP JUMPDEST PUSH1 0x3 PUSH0 DUP1 APPROVE
// SourceMappings: 68:1:0:-:0;60:10;109:1;106;95:16;153:1;150;136:19;168:26;192:1;188:2;185:1;168:26;;210:28;207:52;;22:253;239:20;255:1;252;241:16;
