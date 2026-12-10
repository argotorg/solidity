contract C {
    function f() public {
        assembly {
            pop(txtrace(1, 0))
            eventdatacopy(0, 0, 0, 32)
        }
    }
}
// ====
// EVMVersion: =bogota
// ----
// TypeError 4473: (74-81): The "txtrace" instruction is only available for @future-compatible VMs (you are currently compiling for "bogota").
// TypeError 3950: (74-87): Expected expression to evaluate to one value, but got 0 values instead.
// TypeError 4473: (101-114): The "eventdatacopy" instruction is only available for @future-compatible VMs (you are currently compiling for "bogota").
