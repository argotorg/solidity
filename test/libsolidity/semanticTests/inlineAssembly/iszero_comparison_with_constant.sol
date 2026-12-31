contract C {
    function u3(uint256 x) public pure returns (bool a, bool b, bool c, bool d) {
        assembly {
            a := iszero(gt(x, 3))
            b := iszero(lt(x, 3))
            c := iszero(gt(3, x))
            d := iszero(lt(3, x))
        }
    }
    function uFe(uint256 x) public pure returns (bool a, bool b, bool c, bool d) {
        assembly {
            a := iszero(gt(x, 0xfe))
            b := iszero(lt(x, 0xff))
            c := iszero(gt(0xff, x))
            d := iszero(lt(0xfe, x))
        }
    }
    function u255(uint256 x) public pure returns (bool a, bool b, bool c, bool d) {
        assembly {
            a := iszero(gt(x, 0xff))
            b := iszero(lt(x, 0x100))
            c := iszero(gt(0x100, x))
            d := iszero(lt(0xff, x))
        }
    }
    function uEdge(uint256 x) public pure returns (bool a, bool b, bool c, bool d) {
        assembly {
            a := iszero(gt(x, 0))
            b := iszero(lt(x, 0))
            c := iszero(gt(x, 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff))
            d := iszero(lt(x, 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff))
        }
    }
    function s(int256 x) public pure returns (bool a, bool b, bool c, bool d, bool e, bool f) {
        assembly {
            a := iszero(sgt(x, 3))
            b := iszero(slt(x, 3))
            c := iszero(sgt(x, 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff))
            d := iszero(slt(x, 0))
            e := iszero(sgt(3, x))
            f := iszero(slt(0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff, x))
        }
    }
    function sEdge(int256 x) public pure returns (bool a, bool b, bool c, bool d) {
        assembly {
            a := iszero(sgt(x, 0x7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff))
            b := iszero(slt(x, 0x8000000000000000000000000000000000000000000000000000000000000000))
            c := iszero(slt(x, 0x7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff))
            d := iszero(sgt(x, 0x8000000000000000000000000000000000000000000000000000000000000000))
        }
    }
}
// ----
// u3(uint256): 2 -> true, false, false, true
// u3(uint256): 3 -> true, true, true, true
// u3(uint256): 4 -> false, true, true, false
// u3(uint256): 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff -> false, true, true, false
// uFe(uint256): 254 -> true, false, false, true
// uFe(uint256): 255 -> false, true, true, false
// u255(uint256): 255 -> true, false, false, true
// u255(uint256): 256 -> false, true, true, false
// uEdge(uint256): 0 -> true, true, true, false
// uEdge(uint256): 1 -> false, true, true, false
// uEdge(uint256): 0xffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff -> false, true, true, true
// s(int256): -1 -> true, false, true, false, false, true
// s(int256): 0 -> true, false, false, true, false, false
// s(int256): 3 -> true, true, false, true, true, false
// s(int256): 4 -> false, true, false, true, true, false
// sEdge(int256): 57896044618658097711785492504343953926634992332820282019728792003956564819967 -> true, true, true, false
// sEdge(int256): -57896044618658097711785492504343953926634992332820282019728792003956564819968 -> true, true, false, true
// sEdge(int256): 0 -> true, true, false, false
