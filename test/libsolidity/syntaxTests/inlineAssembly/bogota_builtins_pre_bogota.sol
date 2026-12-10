contract C {
    function f() public {
        assembly {
            approve(0, 0, 3)
            pop(txparam(1))
            pop(framedataload(0, 0))
            framedatacopy(0, 0, 32, 0)
            pop(frameparam(0, 2))
            pop(hasclaim(1, 2, 3))
            setselfdelegate(1)
        }
    }
}
// ====
// EVMVersion: =osaka
// ----
// TypeError 8777: (70-77): The "approve" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 8777: (103-110): The "txparam" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 3950: (103-113): Expected expression to evaluate to one value, but got 0 values instead.
// TypeError 8777: (131-144): The "framedataload" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 3950: (131-150): Expected expression to evaluate to one value, but got 0 values instead.
// TypeError 8777: (164-177): The "framedatacopy" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 8777: (207-217): The "frameparam" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 3950: (207-223): Expected expression to evaluate to one value, but got 0 values instead.
// TypeError 8777: (241-249): The "hasclaim" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 3950: (241-258): Expected expression to evaluate to one value, but got 0 values instead.
// TypeError 3911: (272-287): The "setselfdelegate" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
