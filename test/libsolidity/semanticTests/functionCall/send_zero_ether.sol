// Sending zero ether to a contract should still invoke the receive ether function
// (it previously did not because the gas stipend was not provided by the EVM)
contract Receiver {
    receive() external payable {}
}


contract Main {
    constructor() payable {}

    function s() public returns (bool) {
        Receiver r = new Receiver();
        return payable(r).send(0);
    }
}
// ----
// constructor(), 20 wei ->
// gas irOptimized: 56150
// gas irOptimized code: 35200
// gas legacy: 57573
// gas legacy code: 53000
// gas legacyOptimized: 56477
// gas legacyOptimized code: 39600
// s() -> true
