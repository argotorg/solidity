interface I {
    function g(
        uint, uint, uint, uint, uint, uint, uint, uint,
        uint, uint, uint, uint, uint
    ) external payable;
}

contract C {
    function f(I i) public {
        // Value and gas take up two slots, so 13 arguments are enough to make
        // the function identifier 17 slots deep when it is copied to memory.
        i.g{value: 1, gas: 2}(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}
