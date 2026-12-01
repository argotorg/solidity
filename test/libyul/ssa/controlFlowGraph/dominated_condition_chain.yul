{
    let a := calldataload(0)
    let b := calldataload(32)
    if iszero(a) {
        revert(0, 0)
    }
    if iszero(b) {
        revert(0, 0)
    }
    // a is known to be nonzero from two branches earlier
    if a {
        sstore(0, b)
    }
    sstore(1, 1)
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
// Block 0; (0, max 4)\nLiveIn: \l\
// LiveOut: v3[2]\l\nUsed: \l\nv1 := calldataload(0x00)\l\
// v3 := calldataload(0x20)\l\
// v4 := iszero(v1)\l\
// "];
// Block0_0 -> Block0_0Exit;
// Block0_0Exit [label="{ If v4 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_0Exit:0 -> Block0_2 [style="solid"];
// Block0_0Exit:1 -> Block0_1 [style="solid"];
// Block0_1 [fillcolor="#FF746C", style=filled, label="\
// Block 1; (1, max 1)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nrevert(0x00, 0x00)\l\
// "];
// Block0_1Exit [label="Terminated"];
// Block0_1 -> Block0_1Exit;
// Block0_2 [fillcolor="#FF746C", style=filled, label="\
// Block 2; (2, max 4)\nLiveIn: v3[2]\l\
// LiveOut: v3[1]\l\nUsed: v3[1]\l\nv11 := iszero(v3)\l\
// "];
// Block0_2 -> Block0_2Exit;
// Block0_2Exit [label="{ If v11 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_2Exit:0 -> Block0_5 [style="solid"];
// Block0_2Exit:1 -> Block0_4 [style="solid"];
// Block0_4 [fillcolor="#FF746C", style=filled, label="\
// Block 4; (3, max 3)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nrevert(0x00, 0x00)\l\
// "];
// Block0_4Exit [label="Terminated"];
// Block0_4 -> Block0_4Exit;
// Block0_5 [fillcolor="#FF746C", style=filled, label="\
// Block 5; (4, max 4)\nLiveIn: v3[1]\l\
// LiveOut: \l\nUsed: v3[1]\l\nsstore(0x00, v3)\l\
// sstore(0x01, 0x01)\l\
// "];
// Block0_5Exit [label="MainExit"];
// Block0_5 -> Block0_5Exit;
// }
