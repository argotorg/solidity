contract C {
    uint a;
    uint x;
    string y;

    function f() public {
        // The string literal takes up no stack slots until it is converted, so the nested tuple
        // grows from one slot to two and has to be moved back to a slot at depth 17.
        ((x, y), a, a, a, a, a, a, a, a, a, a, a, a, a, a, a) =
            ((1, "q"), 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14);
    }
}
