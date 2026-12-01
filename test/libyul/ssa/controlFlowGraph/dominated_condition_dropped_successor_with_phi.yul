{
    let s := calldataload(0)
    if iszero(s) {
        revert(0, 0)
    }
    let x := 7
    // the branch becomes a jump into the body, so the phi of x after it only receives calldataload(32)
    if s {
        x := calldataload(32)
    }
    sstore(0, x)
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
// LiveOut: \l\nUsed: \l\nv1 := calldataload(0x00)\l\
// v2 := iszero(v1)\l\
// "];
// Block0_0 -> Block0_0Exit;
// Block0_0Exit [label="{ If v2 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_0Exit:0 -> Block0_2 [style="solid"];
// Block0_0Exit:1 -> Block0_1 [style="solid"];
// Block0_1 [fillcolor="#FF746C", style=filled, label="\
// Block 1; (1, max 1)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nrevert(0x00, 0x00)\l\
// "];
// Block0_1Exit [label="Terminated"];
// Block0_1 -> Block0_1Exit;
// Block0_2 [fillcolor="#FF746C", style=filled, label="\
// Block 2; (2, max 2)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nv11 := calldataload(0x20)\l\
// sstore(0x00, v11)\l\
// "];
// Block0_2Exit [label="MainExit"];
// Block0_2 -> Block0_2Exit;
// }
