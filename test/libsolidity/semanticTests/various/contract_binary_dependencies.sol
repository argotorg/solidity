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
// ----
// constructor() ->
// gas irOptimized: 56267
// gas irOptimized code: 35000
