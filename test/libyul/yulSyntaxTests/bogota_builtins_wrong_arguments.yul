{
    approve(0, 0)
    let a := txparam()
    let b := framedataload(0)
    framedatacopy(0, 0, 32)
    let c := frameparam(0)
    let d := hasclaim(1, 2)
}
// ====
// EVMVersion: >=bogota
// ----
// TypeError 7000: (6-13): Function "approve" expects 3 arguments but got 2.
// TypeError 7000: (33-40): Function "txparam" expects 1 arguments but got 0.
// TypeError 7000: (56-69): Function "framedataload" expects 2 arguments but got 1.
// TypeError 7000: (77-90): Function "framedatacopy" expects 4 arguments but got 3.
// TypeError 7000: (114-124): Function "frameparam" expects 2 arguments but got 1.
// TypeError 7000: (141-149): Function "hasclaim" expects 3 arguments but got 2.
