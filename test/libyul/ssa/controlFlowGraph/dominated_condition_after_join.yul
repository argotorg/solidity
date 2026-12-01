{
    let c := calldataload(0)
    if c {
        sstore(0, 1)
    }
    // both paths join here, so c is unknown and the branch stays
    if c {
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
// Block0_0 [label="\
// Block 0; (0, max 4)\nLiveIn: \l\
// LiveOut: v1[1]\l\nUsed: \l\nv1 := calldataload(0x00)\l\
// "];
// Block0_0 -> Block0_0Exit;
// Block0_0Exit [label="{ If v1 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_0Exit:0 -> Block0_2 [style="solid"];
// Block0_0Exit:1 -> Block0_1 [style="solid"];
// Block0_1 [label="\
// Block 1; (1, max 4)\nLiveIn: v1[1]\l\
// LiveOut: v1[1]\l\nUsed: \l\nsstore(0x00, 0x01)\l\
// "];
// Block0_1 -> Block0_1Exit [arrowhead=none];
// Block0_1Exit [label="Jump" shape=oval];
// Block0_1Exit -> Block0_2 [style="solid"];
// Block0_2 [label="\
// Block 2; (2, max 4)\nLiveIn: v1[1]\l\
// LiveOut: \l\nUsed: v1[1]\l\n"];
// Block0_2 -> Block0_2Exit;
// Block0_2Exit [label="{ If v1 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_2Exit:0 -> Block0_4 [style="solid"];
// Block0_2Exit:1 -> Block0_3 [style="solid"];
// Block0_3 [label="\
// Block 3; (3, max 4)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nsstore(0x01, 0x01)\l\
// "];
// Block0_3 -> Block0_3Exit [arrowhead=none];
// Block0_3Exit [label="Jump" shape=oval];
// Block0_3Exit -> Block0_4 [style="solid"];
// Block0_4 [label="\
// Block 4; (4, max 4)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nsstore(0x02, 0x02)\l\
// "];
// Block0_4Exit [label="MainExit"];
// Block0_4 -> Block0_4Exit;
// }
