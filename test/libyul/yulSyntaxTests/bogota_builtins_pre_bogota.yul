{
    approve(0, 0, 3)
    let a := txparam(1)
    let b := framedataload(0, 0)
    framedatacopy(0, 0, 32, 0)
    let c := frameparam(0, 2)
    let d := hasclaim(1, 2, 3)
    setselfdelegate(1)
}
// ====
// EVMVersion: =osaka
// ----
// TypeError 8777: (6-13): The "approve" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 8777: (36-43): The "txparam" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// DeclarationError 3812: (27-46): Variable count mismatch for declaration of "a": 1 variables and 0 values.
// TypeError 8777: (60-73): The "framedataload" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// DeclarationError 3812: (51-79): Variable count mismatch for declaration of "b": 1 variables and 0 values.
// TypeError 8777: (84-97): The "framedatacopy" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// TypeError 8777: (124-134): The "frameparam" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// DeclarationError 3812: (115-140): Variable count mismatch for declaration of "c": 1 variables and 0 values.
// TypeError 8777: (154-162): The "hasclaim" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
// DeclarationError 3812: (145-171): Variable count mismatch for declaration of "d": 1 variables and 0 values.
// TypeError 3911: (176-191): The "setselfdelegate" instruction is only available for Bogota-compatible VMs (you are currently compiling for "osaka").
