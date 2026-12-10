contract C {
    function f(uint256 i) public view returns (bytes4 selector, uint256 length) {
        bytes32 word = tx.framedataword(i, 0);
        selector = bytes4(tx.framedataword(i, 4));
        bytes memory data = tx.framedata(i);
        length = data.length + tx.framedata(1).length;
        word;
    }
}
// ====
// EVMVersion: >=bogota
// ----
