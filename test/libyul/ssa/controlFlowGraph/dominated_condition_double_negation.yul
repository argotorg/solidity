{
    let s := calldataload(0)
    if iszero(iszero(s)) {
        revert(0, 0)
    }
    // s is zero here, so neither body is executed
    if s {
        sstore(0, 1)
    }
    if iszero(iszero(s)) {
        sstore(1, 1)
    }
    sstore(2, 2)
}
// ----
// digraph SSACFG {
// nodesep=0.7;
// graph[fontname="DejaVu Sans"]
// node[shape=box,fontname="DejaVu Sans"];
//
// Entry [label="Entry"];
// Entry -> Block0_0;
// Block0_0 [fillcolor="#FF746C", style=filled, label="\
// Block 0; (0, max 2)\nLiveIn: \l\
// LiveOut: v1[1]\l\nUsed: \l\nv1 := calldataload(0x00)\l\
// v2 := iszero(v1)\l\
// v3 := iszero(v2)\l\
// "];
// Block0_0 -> Block0_0Exit;
// Block0_0Exit [label="{ If v3 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_0Exit:0 -> Block0_2 [style="solid"];
// Block0_0Exit:1 -> Block0_1 [style="solid"];
// Block0_1 [fillcolor="#FF746C", style=filled, label="\
// Block 1; (1, max 1)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nrevert(0x00, 0x00)\l\
// "];
// Block0_1Exit [label="Terminated"];
// Block0_1 -> Block0_1Exit;
// Block0_2 [fillcolor="#FF746C", style=filled, label="\
// Block 2; (2, max 2)\nLiveIn: v1[1]\l\
// LiveOut: \l\nUsed: v1[1]\l\nv15 := iszero(v1)\l\
// sstore(0x02, 0x02)\l\
// "];
// Block0_2Exit [label="MainExit"];
// Block0_2 -> Block0_2Exit;
// }
