{
  let a := 0x10000000000000000000000000000000000000000000
  let x := 0x11000000000000000000000000000000000000ffffffffffffffffffffffff23
  let y := 0xfffffffff00000000000000000000000000000000000000000000000000000ff
  for { let i := 0xff00000000000 } lt(i, 873687623427364) { i := add(i, 3234234234234) } {
  }
}
// ====
// EVMVersion: >=amsterdam
// ----
// step: constantOptimiser
//
// {
//     let a := shl(172, 1)
//     let x := add(shl(248, 17), sub(shl(104, 1), 221))
//     let y := not(sub(shl(220, 1), 256))
//     for { let i := shl(44, 255) }
//     lt(i, 873687623427364)
//     { i := add(i, 3234234234234) }
//     { }
// }
