contract C {
    function f() public view {
        tx.balancechanges;
        tx.slotchanges;
        tx.codechanges;
        tx.noncechanges;
        tx.eventcount;
        tx.gasprecharge;
        tx.gaspayer;
    }
}
// ====
// EVMVersion: <@future
// ----
// TypeError 5214: (52-69): "balancechanges" is not supported by the VM version.
// TypeError 5214: (79-93): "slotchanges" is not supported by the VM version.
// TypeError 5214: (103-117): "codechanges" is not supported by the VM version.
// TypeError 5214: (127-142): "noncechanges" is not supported by the VM version.
// TypeError 5214: (152-165): "eventcount" is not supported by the VM version.
// TypeError 5214: (175-190): "gasprecharge" is not supported by the VM version.
// TypeError 5214: (200-211): "gaspayer" is not supported by the VM version.
