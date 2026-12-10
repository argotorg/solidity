contract C {
    function a() public {
        tx.approve(3);
    }
    function b(bytes memory data) public {
        tx.approve(2, data);
    }
    function c() public {
        tx.approve(1, "data");
    }
    function d() public {
        tx.approve(2, hex"abcd");
    }
    function e() public {
        tx.approve(tx.framescope(tx.frameindex), abi.encode(1));
    }
}
// ====
// EVMVersion: >=bogota
// ----
