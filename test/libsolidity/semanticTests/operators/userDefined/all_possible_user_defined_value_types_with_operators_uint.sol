type Uint8 is uint8;
type Uint16 is uint16;
type Uint24 is uint24;
type Uint32 is uint32;
type Uint40 is uint40;
type Uint48 is uint48;
type Uint56 is uint56;
type Uint64 is uint64;
type Uint72 is uint72;
type Uint80 is uint80;
type Uint88 is uint88;
type Uint96 is uint96;
type Uint104 is uint104;
type Uint112 is uint112;
type Uint120 is uint120;
type Uint128 is uint128;
type Uint136 is uint136;
type Uint144 is uint144;
type Uint152 is uint152;
type Uint160 is uint160;
type Uint168 is uint168;
type Uint176 is uint176;
type Uint184 is uint184;
type Uint192 is uint192;
type Uint200 is uint200;
type Uint208 is uint208;
type Uint216 is uint216;
type Uint224 is uint224;
type Uint232 is uint232;
type Uint240 is uint240;
type Uint248 is uint248;
type Uint256 is uint256;
type Uint is uint;

using {bitorUint8 as |, bitnotUint8 as ~} for Uint8 global;
using {bitorUint16 as |, bitnotUint16 as ~} for Uint16 global;
using {bitorUint24 as |, bitnotUint24 as ~} for Uint24 global;
using {bitorUint32 as |, bitnotUint32 as ~} for Uint32 global;
using {bitorUint40 as |, bitnotUint40 as ~} for Uint40 global;
using {bitorUint48 as |, bitnotUint48 as ~} for Uint48 global;
using {bitorUint56 as |, bitnotUint56 as ~} for Uint56 global;
using {bitorUint64 as |, bitnotUint64 as ~} for Uint64 global;
using {bitorUint72 as |, bitnotUint72 as ~} for Uint72 global;
using {bitorUint80 as |, bitnotUint80 as ~} for Uint80 global;
using {bitorUint88 as |, bitnotUint88 as ~} for Uint88 global;
using {bitorUint96 as |, bitnotUint96 as ~} for Uint96 global;
using {bitorUint104 as |, bitnotUint104 as ~} for Uint104 global;
using {bitorUint112 as |, bitnotUint112 as ~} for Uint112 global;
using {bitorUint120 as |, bitnotUint120 as ~} for Uint120 global;
using {bitorUint128 as |, bitnotUint128 as ~} for Uint128 global;
using {bitorUint136 as |, bitnotUint136 as ~} for Uint136 global;
using {bitorUint144 as |, bitnotUint144 as ~} for Uint144 global;
using {bitorUint152 as |, bitnotUint152 as ~} for Uint152 global;
using {bitorUint160 as |, bitnotUint160 as ~} for Uint160 global;
using {bitorUint168 as |, bitnotUint168 as ~} for Uint168 global;
using {bitorUint176 as |, bitnotUint176 as ~} for Uint176 global;
using {bitorUint184 as |, bitnotUint184 as ~} for Uint184 global;
using {bitorUint192 as |, bitnotUint192 as ~} for Uint192 global;
using {bitorUint200 as |, bitnotUint200 as ~} for Uint200 global;
using {bitorUint208 as |, bitnotUint208 as ~} for Uint208 global;
using {bitorUint216 as |, bitnotUint216 as ~} for Uint216 global;
using {bitorUint224 as |, bitnotUint224 as ~} for Uint224 global;
using {bitorUint232 as |, bitnotUint232 as ~} for Uint232 global;
using {bitorUint240 as |, bitnotUint240 as ~} for Uint240 global;
using {bitorUint248 as |, bitnotUint248 as ~} for Uint248 global;
using {bitorUint256 as |, bitnotUint256 as ~} for Uint256 global;
using {bitorUint as |, bitnotUint as ~} for Uint global;

function bitorUint8(Uint8 x, Uint8 y) pure returns (Uint8) { return Uint8.wrap(Uint8.unwrap(x) | Uint8.unwrap(y)); }
function bitorUint16(Uint16 x, Uint16 y) pure returns (Uint16) { return Uint16.wrap(Uint16.unwrap(x) | Uint16.unwrap(y)); }
function bitorUint24(Uint24 x, Uint24 y) pure returns (Uint24) { return Uint24.wrap(Uint24.unwrap(x) | Uint24.unwrap(y)); }
function bitorUint32(Uint32 x, Uint32 y) pure returns (Uint32) { return Uint32.wrap(Uint32.unwrap(x) | Uint32.unwrap(y)); }
function bitorUint40(Uint40 x, Uint40 y) pure returns (Uint40) { return Uint40.wrap(Uint40.unwrap(x) | Uint40.unwrap(y)); }
function bitorUint48(Uint48 x, Uint48 y) pure returns (Uint48) { return Uint48.wrap(Uint48.unwrap(x) | Uint48.unwrap(y)); }
function bitorUint56(Uint56 x, Uint56 y) pure returns (Uint56) { return Uint56.wrap(Uint56.unwrap(x) | Uint56.unwrap(y)); }
function bitorUint64(Uint64 x, Uint64 y) pure returns (Uint64) { return Uint64.wrap(Uint64.unwrap(x) | Uint64.unwrap(y)); }
function bitorUint72(Uint72 x, Uint72 y) pure returns (Uint72) { return Uint72.wrap(Uint72.unwrap(x) | Uint72.unwrap(y)); }
function bitorUint80(Uint80 x, Uint80 y) pure returns (Uint80) { return Uint80.wrap(Uint80.unwrap(x) | Uint80.unwrap(y)); }
function bitorUint88(Uint88 x, Uint88 y) pure returns (Uint88) { return Uint88.wrap(Uint88.unwrap(x) | Uint88.unwrap(y)); }
function bitorUint96(Uint96 x, Uint96 y) pure returns (Uint96) { return Uint96.wrap(Uint96.unwrap(x) | Uint96.unwrap(y)); }
function bitorUint104(Uint104 x, Uint104 y) pure returns (Uint104) { return Uint104.wrap(Uint104.unwrap(x) | Uint104.unwrap(y)); }
function bitorUint112(Uint112 x, Uint112 y) pure returns (Uint112) { return Uint112.wrap(Uint112.unwrap(x) | Uint112.unwrap(y)); }
function bitorUint120(Uint120 x, Uint120 y) pure returns (Uint120) { return Uint120.wrap(Uint120.unwrap(x) | Uint120.unwrap(y)); }
function bitorUint128(Uint128 x, Uint128 y) pure returns (Uint128) { return Uint128.wrap(Uint128.unwrap(x) | Uint128.unwrap(y)); }
function bitorUint136(Uint136 x, Uint136 y) pure returns (Uint136) { return Uint136.wrap(Uint136.unwrap(x) | Uint136.unwrap(y)); }
function bitorUint144(Uint144 x, Uint144 y) pure returns (Uint144) { return Uint144.wrap(Uint144.unwrap(x) | Uint144.unwrap(y)); }
function bitorUint152(Uint152 x, Uint152 y) pure returns (Uint152) { return Uint152.wrap(Uint152.unwrap(x) | Uint152.unwrap(y)); }
function bitorUint160(Uint160 x, Uint160 y) pure returns (Uint160) { return Uint160.wrap(Uint160.unwrap(x) | Uint160.unwrap(y)); }
function bitorUint168(Uint168 x, Uint168 y) pure returns (Uint168) { return Uint168.wrap(Uint168.unwrap(x) | Uint168.unwrap(y)); }
function bitorUint176(Uint176 x, Uint176 y) pure returns (Uint176) { return Uint176.wrap(Uint176.unwrap(x) | Uint176.unwrap(y)); }
function bitorUint184(Uint184 x, Uint184 y) pure returns (Uint184) { return Uint184.wrap(Uint184.unwrap(x) | Uint184.unwrap(y)); }
function bitorUint192(Uint192 x, Uint192 y) pure returns (Uint192) { return Uint192.wrap(Uint192.unwrap(x) | Uint192.unwrap(y)); }
function bitorUint200(Uint200 x, Uint200 y) pure returns (Uint200) { return Uint200.wrap(Uint200.unwrap(x) | Uint200.unwrap(y)); }
function bitorUint208(Uint208 x, Uint208 y) pure returns (Uint208) { return Uint208.wrap(Uint208.unwrap(x) | Uint208.unwrap(y)); }
function bitorUint216(Uint216 x, Uint216 y) pure returns (Uint216) { return Uint216.wrap(Uint216.unwrap(x) | Uint216.unwrap(y)); }
function bitorUint224(Uint224 x, Uint224 y) pure returns (Uint224) { return Uint224.wrap(Uint224.unwrap(x) | Uint224.unwrap(y)); }
function bitorUint232(Uint232 x, Uint232 y) pure returns (Uint232) { return Uint232.wrap(Uint232.unwrap(x) | Uint232.unwrap(y)); }
function bitorUint240(Uint240 x, Uint240 y) pure returns (Uint240) { return Uint240.wrap(Uint240.unwrap(x) | Uint240.unwrap(y)); }
function bitorUint248(Uint248 x, Uint248 y) pure returns (Uint248) { return Uint248.wrap(Uint248.unwrap(x) | Uint248.unwrap(y)); }
function bitorUint256(Uint256 x, Uint256 y) pure returns (Uint256) { return Uint256.wrap(Uint256.unwrap(x) | Uint256.unwrap(y)); }
function bitorUint(Uint x, Uint y) pure returns (Uint) { return Uint.wrap(Uint.unwrap(x) | Uint.unwrap(y)); }

function bitnotUint8(Uint8 x) pure returns (Uint8) { return Uint8.wrap(~Uint8.unwrap(x)); }
function bitnotUint16(Uint16 x) pure returns (Uint16) { return Uint16.wrap(~Uint16.unwrap(x)); }
function bitnotUint24(Uint24 x) pure returns (Uint24) { return Uint24.wrap(~Uint24.unwrap(x)); }
function bitnotUint32(Uint32 x) pure returns (Uint32) { return Uint32.wrap(~Uint32.unwrap(x)); }
function bitnotUint40(Uint40 x) pure returns (Uint40) { return Uint40.wrap(~Uint40.unwrap(x)); }
function bitnotUint48(Uint48 x) pure returns (Uint48) { return Uint48.wrap(~Uint48.unwrap(x)); }
function bitnotUint56(Uint56 x) pure returns (Uint56) { return Uint56.wrap(~Uint56.unwrap(x)); }
function bitnotUint64(Uint64 x) pure returns (Uint64) { return Uint64.wrap(~Uint64.unwrap(x)); }
function bitnotUint72(Uint72 x) pure returns (Uint72) { return Uint72.wrap(~Uint72.unwrap(x)); }
function bitnotUint80(Uint80 x) pure returns (Uint80) { return Uint80.wrap(~Uint80.unwrap(x)); }
function bitnotUint88(Uint88 x) pure returns (Uint88) { return Uint88.wrap(~Uint88.unwrap(x)); }
function bitnotUint96(Uint96 x) pure returns (Uint96) { return Uint96.wrap(~Uint96.unwrap(x)); }
function bitnotUint104(Uint104 x) pure returns (Uint104) { return Uint104.wrap(~Uint104.unwrap(x)); }
function bitnotUint112(Uint112 x) pure returns (Uint112) { return Uint112.wrap(~Uint112.unwrap(x)); }
function bitnotUint120(Uint120 x) pure returns (Uint120) { return Uint120.wrap(~Uint120.unwrap(x)); }
function bitnotUint128(Uint128 x) pure returns (Uint128) { return Uint128.wrap(~Uint128.unwrap(x)); }
function bitnotUint136(Uint136 x) pure returns (Uint136) { return Uint136.wrap(~Uint136.unwrap(x)); }
function bitnotUint144(Uint144 x) pure returns (Uint144) { return Uint144.wrap(~Uint144.unwrap(x)); }
function bitnotUint152(Uint152 x) pure returns (Uint152) { return Uint152.wrap(~Uint152.unwrap(x)); }
function bitnotUint160(Uint160 x) pure returns (Uint160) { return Uint160.wrap(~Uint160.unwrap(x)); }
function bitnotUint168(Uint168 x) pure returns (Uint168) { return Uint168.wrap(~Uint168.unwrap(x)); }
function bitnotUint176(Uint176 x) pure returns (Uint176) { return Uint176.wrap(~Uint176.unwrap(x)); }
function bitnotUint184(Uint184 x) pure returns (Uint184) { return Uint184.wrap(~Uint184.unwrap(x)); }
function bitnotUint192(Uint192 x) pure returns (Uint192) { return Uint192.wrap(~Uint192.unwrap(x)); }
function bitnotUint200(Uint200 x) pure returns (Uint200) { return Uint200.wrap(~Uint200.unwrap(x)); }
function bitnotUint208(Uint208 x) pure returns (Uint208) { return Uint208.wrap(~Uint208.unwrap(x)); }
function bitnotUint216(Uint216 x) pure returns (Uint216) { return Uint216.wrap(~Uint216.unwrap(x)); }
function bitnotUint224(Uint224 x) pure returns (Uint224) { return Uint224.wrap(~Uint224.unwrap(x)); }
function bitnotUint232(Uint232 x) pure returns (Uint232) { return Uint232.wrap(~Uint232.unwrap(x)); }
function bitnotUint240(Uint240 x) pure returns (Uint240) { return Uint240.wrap(~Uint240.unwrap(x)); }
function bitnotUint248(Uint248 x) pure returns (Uint248) { return Uint248.wrap(~Uint248.unwrap(x)); }
function bitnotUint256(Uint256 x) pure returns (Uint256) { return Uint256.wrap(~Uint256.unwrap(x)); }
function bitnotUint(Uint x) pure returns (Uint) { return Uint.wrap(~Uint.unwrap(x)); }

contract C {
    function testUintBinary() public pure {
        assert(Uint8.unwrap(Uint8.wrap(1) | Uint8.wrap(2)) == 3);
        assert(Uint16.unwrap(Uint16.wrap(1) | Uint16.wrap(2)) == 3);
        assert(Uint24.unwrap(Uint24.wrap(1) | Uint24.wrap(2)) == 3);
        assert(Uint32.unwrap(Uint32.wrap(1) | Uint32.wrap(2)) == 3);
        assert(Uint40.unwrap(Uint40.wrap(1) | Uint40.wrap(2)) == 3);
        assert(Uint48.unwrap(Uint48.wrap(1) | Uint48.wrap(2)) == 3);
        assert(Uint56.unwrap(Uint56.wrap(1) | Uint56.wrap(2)) == 3);
        assert(Uint64.unwrap(Uint64.wrap(1) | Uint64.wrap(2)) == 3);
        assert(Uint72.unwrap(Uint72.wrap(1) | Uint72.wrap(2)) == 3);
        assert(Uint80.unwrap(Uint80.wrap(1) | Uint80.wrap(2)) == 3);
        assert(Uint88.unwrap(Uint88.wrap(1) | Uint88.wrap(2)) == 3);
        assert(Uint96.unwrap(Uint96.wrap(1) | Uint96.wrap(2)) == 3);
        assert(Uint104.unwrap(Uint104.wrap(1) | Uint104.wrap(2)) == 3);
        assert(Uint112.unwrap(Uint112.wrap(1) | Uint112.wrap(2)) == 3);
        assert(Uint120.unwrap(Uint120.wrap(1) | Uint120.wrap(2)) == 3);
        assert(Uint128.unwrap(Uint128.wrap(1) | Uint128.wrap(2)) == 3);
        assert(Uint136.unwrap(Uint136.wrap(1) | Uint136.wrap(2)) == 3);
        assert(Uint144.unwrap(Uint144.wrap(1) | Uint144.wrap(2)) == 3);
        assert(Uint152.unwrap(Uint152.wrap(1) | Uint152.wrap(2)) == 3);
        assert(Uint160.unwrap(Uint160.wrap(1) | Uint160.wrap(2)) == 3);
        assert(Uint168.unwrap(Uint168.wrap(1) | Uint168.wrap(2)) == 3);
        assert(Uint176.unwrap(Uint176.wrap(1) | Uint176.wrap(2)) == 3);
        assert(Uint184.unwrap(Uint184.wrap(1) | Uint184.wrap(2)) == 3);
        assert(Uint192.unwrap(Uint192.wrap(1) | Uint192.wrap(2)) == 3);
        assert(Uint200.unwrap(Uint200.wrap(1) | Uint200.wrap(2)) == 3);
        assert(Uint208.unwrap(Uint208.wrap(1) | Uint208.wrap(2)) == 3);
        assert(Uint216.unwrap(Uint216.wrap(1) | Uint216.wrap(2)) == 3);
        assert(Uint224.unwrap(Uint224.wrap(1) | Uint224.wrap(2)) == 3);
        assert(Uint232.unwrap(Uint232.wrap(1) | Uint232.wrap(2)) == 3);
        assert(Uint240.unwrap(Uint240.wrap(1) | Uint240.wrap(2)) == 3);
        assert(Uint248.unwrap(Uint248.wrap(1) | Uint248.wrap(2)) == 3);
        assert(Uint256.unwrap(Uint256.wrap(1) | Uint256.wrap(2)) == 3);
        assert(Uint.unwrap(Uint.wrap(1) | Uint.wrap(2)) == 3);
    }

    function testUintUnary() public pure {
        assert(Uint8.unwrap(~Uint8.wrap(1)) == ~uint8(1));
        assert(Uint16.unwrap(~Uint16.wrap(1)) == ~uint16(1));
        assert(Uint24.unwrap(~Uint24.wrap(1)) == ~uint24(1));
        assert(Uint32.unwrap(~Uint32.wrap(1)) == ~uint32(1));
        assert(Uint40.unwrap(~Uint40.wrap(1)) == ~uint40(1));
        assert(Uint48.unwrap(~Uint48.wrap(1)) == ~uint48(1));
        assert(Uint56.unwrap(~Uint56.wrap(1)) == ~uint56(1));
        assert(Uint64.unwrap(~Uint64.wrap(1)) == ~uint64(1));
        assert(Uint72.unwrap(~Uint72.wrap(1)) == ~uint72(1));
        assert(Uint80.unwrap(~Uint80.wrap(1)) == ~uint80(1));
        assert(Uint88.unwrap(~Uint88.wrap(1)) == ~uint88(1));
        assert(Uint96.unwrap(~Uint96.wrap(1)) == ~uint96(1));
        assert(Uint104.unwrap(~Uint104.wrap(1)) == ~uint104(1));
        assert(Uint112.unwrap(~Uint112.wrap(1)) == ~uint112(1));
        assert(Uint120.unwrap(~Uint120.wrap(1)) == ~uint120(1));
        assert(Uint128.unwrap(~Uint128.wrap(1)) == ~uint128(1));
        assert(Uint136.unwrap(~Uint136.wrap(1)) == ~uint136(1));
        assert(Uint144.unwrap(~Uint144.wrap(1)) == ~uint144(1));
        assert(Uint152.unwrap(~Uint152.wrap(1)) == ~uint152(1));
        assert(Uint160.unwrap(~Uint160.wrap(1)) == ~uint160(1));
        assert(Uint168.unwrap(~Uint168.wrap(1)) == ~uint168(1));
        assert(Uint176.unwrap(~Uint176.wrap(1)) == ~uint176(1));
        assert(Uint184.unwrap(~Uint184.wrap(1)) == ~uint184(1));
        assert(Uint192.unwrap(~Uint192.wrap(1)) == ~uint192(1));
        assert(Uint200.unwrap(~Uint200.wrap(1)) == ~uint200(1));
        assert(Uint208.unwrap(~Uint208.wrap(1)) == ~uint208(1));
        assert(Uint216.unwrap(~Uint216.wrap(1)) == ~uint216(1));
        assert(Uint224.unwrap(~Uint224.wrap(1)) == ~uint224(1));
        assert(Uint232.unwrap(~Uint232.wrap(1)) == ~uint232(1));
        assert(Uint240.unwrap(~Uint240.wrap(1)) == ~uint240(1));
        assert(Uint248.unwrap(~Uint248.wrap(1)) == ~uint248(1));
        assert(Uint256.unwrap(~Uint256.wrap(1)) == ~uint256(1));
        assert(Uint.unwrap(~Uint.wrap(1)) == ~uint(1));
    }
}
// ----
// testUintBinary() ->
// testUintUnary() ->
