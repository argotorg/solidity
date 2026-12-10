contract C {
    function f(uint256 i) public view {
        tx.frametarget(i);
        tx.framegaslimit(i);
        tx.framemode(i);
        tx.frameflags(i);
        tx.framedatalength(i);
        tx.framestatus(i);
        tx.framescope(i);
        tx.frameatomic(i);
        tx.framevalue(i);
        tx.framestategaslimit(i);
        tx.framegasused(i);
        tx.framestategasused(i);
    }
}
// ====
// EVMVersion: <bogota
// ----
// TypeError 5214: (61-75): "frametarget" is not supported by the VM version.
// TypeError 5214: (88-104): "framegaslimit" is not supported by the VM version.
// TypeError 5214: (117-129): "framemode" is not supported by the VM version.
// TypeError 5214: (142-155): "frameflags" is not supported by the VM version.
// TypeError 5214: (168-186): "framedatalength" is not supported by the VM version.
// TypeError 5214: (199-213): "framestatus" is not supported by the VM version.
// TypeError 5214: (226-239): "framescope" is not supported by the VM version.
// TypeError 5214: (252-266): "frameatomic" is not supported by the VM version.
// TypeError 5214: (279-292): "framevalue" is not supported by the VM version.
// TypeError 5214: (305-326): "framestategaslimit" is not supported by the VM version.
// TypeError 5214: (339-354): "framegasused" is not supported by the VM version.
// TypeError 5214: (367-387): "framestategasused" is not supported by the VM version.
