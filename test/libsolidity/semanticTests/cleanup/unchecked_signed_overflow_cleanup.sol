contract C {
    function div8(int8 a, int8 b) public pure returns (bytes32 r) {
        int8 x;
        unchecked { x = a / b; }
        assembly { r := x }
    }
    function divAssign8(int8 a, int8 b) public pure returns (bytes32 r) {
        unchecked { a /= b; }
        assembly { r := a }
    }
    function div16(int16 a, int16 b) public pure returns (bytes32 r) {
        int16 x;
        unchecked { x = a / b; }
        assembly { r := x }
    }
    function div32(int32 a, int32 b) public pure returns (bytes32 r) {
        int32 x;
        unchecked { x = a / b; }
        assembly { r := x }
    }
    function div64(int64 a, int64 b) public pure returns (bytes32 r) {
        int64 x;
        unchecked { x = a / b; }
        assembly { r := x }
    }
    function div128(int128 a, int128 b) public pure returns (bytes32 r) {
        int128 x;
        unchecked { x = a / b; }
        assembly { r := x }
    }
    function div256(int256 a, int256 b) public pure returns (bytes32 r) {
        int256 x;
        unchecked { x = a / b; }
        assembly { r := x }
    }
    function mul8(int8 a, int8 b) public pure returns (bytes32 r) {
        int8 x;
        unchecked { x = a * b; }
        assembly { r := x }
    }
    function mulAssign8(int8 a, int8 b) public pure returns (bytes32 r) {
        unchecked { a *= b; }
        assembly { r := a }
    }
    function mul16(int16 a, int16 b) public pure returns (bytes32 r) {
        int16 x;
        unchecked { x = a * b; }
        assembly { r := x }
    }
    function mul32(int32 a, int32 b) public pure returns (bytes32 r) {
        int32 x;
        unchecked { x = a * b; }
        assembly { r := x }
    }
    function mul64(int64 a, int64 b) public pure returns (bytes32 r) {
        int64 x;
        unchecked { x = a * b; }
        assembly { r := x }
    }
    function mul128(int128 a, int128 b) public pure returns (bytes32 r) {
        int128 x;
        unchecked { x = a * b; }
        assembly { r := x }
    }
    function mul256(int256 a, int256 b) public pure returns (bytes32 r) {
        int256 x;
        unchecked { x = a * b; }
        assembly { r := x }
    }
    function neg8(int8 a) public pure returns (bytes32 r) {
        int8 x;
        unchecked { x = -a; }
        assembly { r := x }
    }
    function neg16(int16 a) public pure returns (bytes32 r) {
        int16 x;
        unchecked { x = -a; }
        assembly { r := x }
    }
    function neg32(int32 a) public pure returns (bytes32 r) {
        int32 x;
        unchecked { x = -a; }
        assembly { r := x }
    }
    function neg64(int64 a) public pure returns (bytes32 r) {
        int64 x;
        unchecked { x = -a; }
        assembly { r := x }
    }
    function neg128(int128 a) public pure returns (bytes32 r) {
        int128 x;
        unchecked { x = -a; }
        assembly { r := x }
    }
    function neg256(int256 a) public pure returns (bytes32 r) {
        int256 x;
        unchecked { x = -a; }
        assembly { r := x }
    }
}
// ====
// compileViaYul: true
// ----
// div8(int8,int8): -128, 1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff80
// div8(int8,int8): -128, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff80
// divAssign8(int8,int8): -128, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff80
// div16(int16,int16): -32768, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff8000
// div32(int32,int32): 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffff80000000, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffff80000000
// div64(int64,int64): 0xffffffffffffffffffffffffffffffffffffffffffffffff8000000000000000, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffff8000000000000000
// div128(int128,int128): 0xffffffffffffffffffffffffffffffff80000000000000000000000000000000, -1 -> 0xffffffffffffffffffffffffffffffff80000000000000000000000000000000
// div256(int256,int256): 0x8000000000000000000000000000000000000000000000000000000000000000, -1 -> 0x8000000000000000000000000000000000000000000000000000000000000000
// mul8(int8,int8): -128, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff80
// mulAssign8(int8,int8): -128, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff80
// mul16(int16,int16): -32768, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff8000
// mul32(int32,int32): 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffff80000000, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffff80000000
// mul64(int64,int64): 0xffffffffffffffffffffffffffffffffffffffffffffffff8000000000000000, -1 -> 0xffffffffffffffffffffffffffffffffffffffffffffffff8000000000000000
// mul128(int128,int128): 0xffffffffffffffffffffffffffffffff80000000000000000000000000000000, -1 -> 0xffffffffffffffffffffffffffffffff80000000000000000000000000000000
// mul256(int256,int256): 0x8000000000000000000000000000000000000000000000000000000000000000, -1 -> 0x8000000000000000000000000000000000000000000000000000000000000000
// neg8(int8): -128 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff80
// neg16(int16): -32768 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff8000
// neg32(int32): 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffff80000000 -> 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffff80000000
// neg64(int64): 0xffffffffffffffffffffffffffffffffffffffffffffffff8000000000000000 -> 0xffffffffffffffffffffffffffffffffffffffffffffffff8000000000000000
// neg128(int128): 0xffffffffffffffffffffffffffffffff80000000000000000000000000000000 -> 0xffffffffffffffffffffffffffffffff80000000000000000000000000000000
// neg256(int256): 0x8000000000000000000000000000000000000000000000000000000000000000 -> 0x8000000000000000000000000000000000000000000000000000000000000000
