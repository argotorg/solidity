{
    let success := call(gas(), calldataload(0), 0, 0, 0, 0, 32)
    if iszero(success) {
        let pos := mload(64)
        returndatacopy(pos, 0, returndatasize())
        revert(pos, returndatasize())
    }
    let expr := 0
    // success is nonzero here, so this becomes a jump into the body
    if success {
        expr := mload(0)
    }
    sstore(0, expr)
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
// LiveOut: \l\nUsed: \l\nv2 := calldataload(0x00)\l\
// v3 := gas()\l\
// v4 := call(v3, v2, 0x00, 0x00, 0x00, 0x00, 0x20)\l\
// v5 := iszero(v4)\l\
// "];
// Block0_0 -> Block0_0Exit;
// Block0_0Exit [label="{ If v5 | { <0> Zero | <1> NonZero }}" shape=Mrecord];
// Block0_0Exit:0 -> Block0_2 [style="solid"];
// Block0_0Exit:1 -> Block0_1 [style="solid"];
// Block0_1 [fillcolor="#FF746C", style=filled, label="\
// Block 1; (1, max 1)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nv7 := mload(0x40)\l\
// v8 := returndatasize()\l\
// returndatacopy(v7, 0x00, v8)\l\
// v10 := returndatasize()\l\
// revert(v7, v10)\l\
// "];
// Block0_1Exit [label="Terminated"];
// Block0_1 -> Block0_1Exit;
// Block0_2 [fillcolor="#FF746C", style=filled, label="\
// Block 2; (2, max 2)\nLiveIn: \l\
// LiveOut: \l\nUsed: \l\nv17 := mload(0x00)\l\
// sstore(0x00, v17)\l\
// "];
// Block0_2Exit [label="MainExit"];
// Block0_2 -> Block0_2Exit;
// }
