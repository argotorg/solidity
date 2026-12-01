{
    let x := calldataload(0)
    if iszero(x) {
        revert(0, 0)
    }
    for {} 1 {} {
        // x is a phi of the loop, not the value known to be nonzero before it, so the branch stays
        if x {
            sstore(0, x)
        }
        x := calldataload(x)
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
// Block 0; (0, max 7)\nLiveIn: \l\
// LiveOut: v1[1]\l\nUsed: \l\nv1 := calldataload(0x00)\l\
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
// Block 2; (2, max 7)\nLiveIn: v1[1]\l\
// LiveOut: ^phi6[1]\l\nUsed: v1[1]\l\n^phi6 := v1\l\
// "];
// Block0_2 -> Block0_2Exit [arrowhead=none];
// Block0_2Exit [label="Jump" shape=oval];
// Block0_2Exit -> Block0_4 [style="solid"];
// Block0_4 [label="\
// Block 4; (3, max 7)\nLiveIn: ^phi6[1]\l\
// LiveOut: phi6[2]\l\nUsed: ^phi6[1]\l\nphi6 := φ(^phi6)\l\
// "];
// Block0_4 -> Block0_4Exit;
// Block0_4Exit [label="{ If phi6 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_4Exit:0 -> Block0_9 [style="solid"];
// Block0_4Exit:1 -> Block0_8 [style="solid"];
// Block0_8 [label="\
// Block 8; (4, max 7)\nLiveIn: phi6[2]\l\
// LiveOut: phi6[1]\l\nUsed: phi6[1]\l\nsstore(0x00, phi6)\l\
// "];
// Block0_8 -> Block0_8Exit [arrowhead=none];
// Block0_8Exit [label="Jump" shape=oval];
// Block0_8Exit -> Block0_9 [style="solid"];
// Block0_9 [label="\
// Block 9; (5, max 7)\nLiveIn: phi6[1]\l\
// LiveOut: v11[1]\l\nUsed: phi6[1]\l\nv11 := calldataload(phi6)\l\
// v13 := calldataload(0x20)\l\
// "];
// Block0_9 -> Block0_9Exit;
// Block0_9Exit [label="{ If v13 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_9Exit:0 -> Block0_11 [style="solid"];
// Block0_9Exit:1 -> Block0_10 [style="solid"];
// Block0_10 [fillcolor="#FF746C", style=filled, label="\
// Block 10; (6, max 6)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nsstore(0x01, 0x01)\l\
// "];
// Block0_10Exit [label="MainExit"];
// Block0_10 -> Block0_10Exit;
// Block0_11 [label="\
// Block 11; (7, max 7)\nLiveIn: v11[1]\l\
// LiveOut: ^phi6[1]\l\nUsed: v11[1]\l\n^phi6 := v11\l\
// "];
// Block0_11 -> Block0_11Exit [arrowhead=none];
// Block0_11Exit [label="Jump" shape=oval];
// Block0_11Exit -> Block0_4 [style="dashed"];
// }
