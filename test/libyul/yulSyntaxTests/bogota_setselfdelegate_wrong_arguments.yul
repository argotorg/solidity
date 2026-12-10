{
    setselfdelegate()
    let f := setselfdelegate(0x1234)
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 7000: (6-21): Function "setselfdelegate" expects 1 arguments but got 0.
// DeclarationError 3812: (28-60): Variable count mismatch for declaration of "f": 1 variables and 0 values.
