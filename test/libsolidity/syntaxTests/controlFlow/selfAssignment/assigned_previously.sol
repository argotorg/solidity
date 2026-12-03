contract C {
    struct S { bool f; }
    S s;
    // Self-assignment of an already assigned pointer.
    function f() internal view {
        S storage x = s;
        x = x;
        x;
    }
    function g() internal view {
        S storage x;
        x = s;
        (x) = x;
        x;
    }
    // Self-assignment only on a path that always reverts.
    function h(bool b) internal view {
        S storage x;
        if (b) {
            x = x;
            revert();
        }
        x = s;
        x;
    }
    // Value types are not affected.
    function i() internal pure returns (uint x) {
        uint y;
        y = y;
        x = x;
        x += y;
    }
    // Memory pointers are not affected.
    function j() internal pure {
        S memory m;
        m = m;
        m;
    }
    // Assigning a different (assigned) pointer is fine.
    function k() internal view {
        S storage x;
        S storage y = s;
        (x, y) = (y, y);
        x;
    }
    // The nested assignment is completed before the variable is read.
    function l() internal view {
        S storage x;
        x = (x = s).f ? x : s;
        x;
    }
}
// ----
