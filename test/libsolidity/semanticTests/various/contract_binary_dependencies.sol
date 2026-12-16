contract A {
    function f() public {
        new B();
    }
}


contract B {
    function f() public {}
}


contract C {
    function f() public {
        new B();
    }
}
// ====
// targetContract: C
// ----
// constructor() ->
// gas irOptimized: 56253
// gas irOptimized code: 35000
