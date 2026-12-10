{
    let a := txtrace(1, 0)
    eventdatacopy(0, 0, 0, 32)
}
// ====
// EVMVersion: =bogota
// ----
// TypeError 4473: (15-22): The "txtrace" instruction is only available for @future-compatible VMs (you are currently compiling for "bogota").
// DeclarationError 3812: (6-28): Variable count mismatch for declaration of "a": 1 variables and 0 values.
// TypeError 4473: (33-46): The "eventdatacopy" instruction is only available for @future-compatible VMs (you are currently compiling for "bogota").
