{
    let c := calldataload(0)
    if calldataload(32) {
        if iszero(c) {
            revert(0, 0)
        }
        sstore(0, 1)
    }
    // c is only known to be nonzero on one of the joined paths, so the branch stays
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
// Block 0; (0, max 6)\nLiveIn: \l\
// LiveOut: v1[2]\l\nUsed: \l\nv1 := calldataload(0x00)\l\
// v3 := calldataload(0x20)\l\
// "];
// Block0_0 -> Block0_0Exit;
// Block0_0Exit [label="{ If v3 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_0Exit:0 -> Block0_2 [style="solid"];
// Block0_0Exit:1 -> Block0_1 [style="solid"];
// Block0_1 [label="\
// Block 1; (1, max 6)\nLiveIn: v1[2]\l\
// LiveOut: v1[1]\l\nUsed: v1[1]\l\nv4 := iszero(v1)\l\
// "];
// Block0_1 -> Block0_1Exit;
// Block0_1Exit [label="{ If v4 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_1Exit:0 -> Block0_4 [style="solid"];
// Block0_1Exit:1 -> Block0_3 [style="solid"];
// Block0_2 [label="\
// Block 2; (4, max 6)\nLiveIn: v1[1]\l\
// LiveOut: \l\nUsed: v1[1]\l\n"];
// Block0_2 -> Block0_2Exit;
// Block0_2Exit [label="{ If v1 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_2Exit:0 -> Block0_7 [style="solid"];
// Block0_2Exit:1 -> Block0_6 [style="solid"];
// Block0_3 [fillcolor="#FF746C", style=filled, label="\
// Block 3; (2, max 2)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nrevert(0x00, 0x00)\l\
// "];
// Block0_3Exit [label="Terminated"];
// Block0_3 -> Block0_3Exit;
// Block0_4 [label="\
// Block 4; (3, max 6)\nLiveIn: v1[1]\l\
// LiveOut: v1[1]\l\nUsed: \l\nsstore(0x00, 0x01)\l\
// "];
// Block0_4 -> Block0_4Exit [arrowhead=none];
// Block0_4Exit [label="Jump" shape=oval];
// Block0_4Exit -> Block0_2 [style="solid"];
// Block0_6 [label="\
// Block 6; (5, max 6)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nsstore(0x01, 0x01)\l\
// "];
// Block0_6 -> Block0_6Exit [arrowhead=none];
// Block0_6Exit [label="Jump" shape=oval];
// Block0_6Exit -> Block0_7 [style="solid"];
// Block0_7 [label="\
// Block 7; (6, max 6)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nsstore(0x02, 0x02)\l\
// "];
// Block0_7Exit [label="MainExit"];
// Block0_7 -> Block0_7Exit;
// }
