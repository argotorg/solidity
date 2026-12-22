contract B
{
}

contract A {
    function different_salt() public returns (bool) {
        B x = new B{salt: "abc"}();
        B y = new B{salt: "abcef"}();
        return x != y;
    }
    function same_salt() public returns (bool) {
        B x = new B{salt: "xyz"}();
        try new B{salt: "xyz"}() {} catch {
            return true;
        }
        return false;
    }
}
// ====
// EVMVersion: >=constantinople
// ----
// different_salt() -> true
// same_salt() -> true
// gas irOptimized: 16515866
// gas irOptimized code: 600
// gas legacy: 16515081
// gas legacy code: 1600
// gas legacyOptimized: 16514939
// gas legacyOptimized code: 1600
// gas ssaCFGOptimized: 16515872
// gas ssaCFGOptimized code: 600
