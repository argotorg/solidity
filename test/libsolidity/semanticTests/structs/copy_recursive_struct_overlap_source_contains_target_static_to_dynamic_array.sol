contract C {
    struct Node {
        Node[] children;
    }

    Node[1] nodes;

    function f() external returns (uint256, uint256) {
        // The static source and the dynamic target share a slot. This source-contains-target
        // overlap is unsupported and its behavior is undefined. Here it reverts.
        nodes[0].children = nodes;
        return (nodes.length, nodes[0].children.length);
    }
}
// ----
// f() -> FAILURE
