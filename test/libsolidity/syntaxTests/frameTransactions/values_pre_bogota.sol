contract C {
    function f() public view {
        tx.txtype;
        tx.nonce;
        tx.sender;
        tx.maxpriorityfee;
        tx.maxfee;
        tx.blobcount;
        tx.sighash;
        tx.framecount;
        tx.frameindex;
        tx.stategasleft;
    }
}
// ====
// EVMVersion: <bogota
// ----
// TypeError 5214: (52-61): "txtype" is not supported by the VM version.
// TypeError 5214: (71-79): "nonce" is not supported by the VM version.
// TypeError 5214: (89-98): "sender" is not supported by the VM version.
// TypeError 5214: (108-125): "maxpriorityfee" is not supported by the VM version.
// TypeError 5214: (135-144): "maxfee" is not supported by the VM version.
// TypeError 5214: (154-166): "blobcount" is not supported by the VM version.
// TypeError 5214: (176-186): "sighash" is not supported by the VM version.
// TypeError 5214: (196-209): "framecount" is not supported by the VM version.
// TypeError 5214: (219-232): "frameindex" is not supported by the VM version.
// TypeError 5214: (242-257): "stategasleft" is not supported by the VM version.
