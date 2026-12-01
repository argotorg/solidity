struct Node {
    uint256 value;
    Node[] children;
    mapping(uint256 => Node) byKey;
}

contract C {
    Node root;
}
// ----
// .resources.types | keys: [
//     "t_array$_t_struct$_Node_$13_storage_$dyn_storage",
//     "t_mapping$_t_uint256_$_t_struct$_Node_$13_storage_$",
//     "t_struct$_Node_$13_storage",
//     "t_uint256"
// ]
// .resources.pointers | keys: [
//     "storage-t_array$_t_struct$_Node_$13_storage_$dyn_storage",
//     "storage-t_mapping$_t_uint256_$_t_struct$_Node_$13_storage_$",
//     "storage-t_struct$_Node_$13_storage",
//     "storage-t_uint256"
// ]
// .resources.types.t_array$_t_struct$_Node_$13_storage_$dyn_storage.contains.type.id: t_struct$_Node_$13_storage
// .resources.types.t_mapping$_t_uint256_$_t_struct$_Node_$13_storage_$.contains.key.type.id: t_uint256
// .resources.types.t_mapping$_t_uint256_$_t_struct$_Node_$13_storage_$.contains.value.type.id: t_struct$_Node_$13_storage
// .resources.types.t_struct$_Node_$13_storage | compact: {
//     "contains | compact": [
//         "value: t_uint256",
//         "children: t_array$_t_struct$_Node_$13_storage_$dyn_storage",
//         "byKey: t_mapping$_t_uint256_$_t_struct$_Node_$13_storage_$"
//     ],
//     "definition": {
//         "location | compact": "source 0, 59+91",
//         "name": "Node"
//     },
//     "kind": "struct"
// }
