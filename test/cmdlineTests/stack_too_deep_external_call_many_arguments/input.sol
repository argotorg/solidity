interface I {
    function g(
        uint, uint, uint, uint, uint, uint, uint, uint,
        uint, uint, uint, uint, uint, uint, uint
    ) external;
}

contract C {
    function f(I i) public {
        // The function identifier is 17 slots deep when it is copied to memory.
        i.g(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}
