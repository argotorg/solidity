{
    let c := calldataload(0)
    for {} c {} {
        // the loop condition decides this branch
        if c {
            sstore(0, 1)
        }
        if calldataload(32) {
            break
        }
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
// Block 0; (0, max 5)\nLiveIn: \l\
// LiveOut: v1[1]\l\nUsed: \l\nv1 := calldataload(0x00)\l\
// "];
// Block0_0 -> Block0_0Exit [arrowhead=none];
// Block0_0Exit [label="Jump" shape=oval];
// Block0_0Exit -> Block0_1 [style="solid"];
// Block0_1 [label="\
// Block 1; (1, max 5)\nLiveIn: v1[1]\l\
// LiveOut: v1[1]\l\nUsed: \l\n"];
// Block0_1 -> Block0_1Exit;
// Block0_1Exit [label="{ If v1 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_1Exit:0 -> Block0_4 [style="solid"];
// Block0_1Exit:1 -> Block0_2 [style="solid"];
// Block0_2 [label="\
// Block 2; (2, max 5)\nLiveIn: v1[1]\l\
// LiveOut: v1[1]\l\nUsed: \l\nsstore(0x00, 0x01)\l\
// v6 := calldataload(0x20)\l\
// "];
// Block0_2 -> Block0_2Exit;
// Block0_2Exit [label="{ If v6 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_2Exit:0 -> Block0_8 [style="solid"];
// Block0_2Exit:1 -> Block0_7 [style="solid"];
// Block0_4 [label="\
// Block 4; (4, max 4)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nsstore(0x01, 0x01)\l\
// "];
// Block0_4Exit [label="MainExit"];
// Block0_4 -> Block0_4Exit;
// Block0_7 [label="\
// Block 7; (3, max 4)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\n"];
// Block0_7 -> Block0_7Exit [arrowhead=none];
// Block0_7Exit [label="Jump" shape=oval];
// Block0_7Exit -> Block0_4 [style="solid"];
// Block0_8 [label="\
// Block 8; (5, max 5)\nLiveIn: v1[1]\l\
// LiveOut: v1[1]\l\nUsed: \l\n"];
// Block0_8 -> Block0_8Exit [arrowhead=none];
// Block0_8Exit [label="Jump" shape=oval];
// Block0_8Exit -> Block0_1 [style="dashed"];
// }
