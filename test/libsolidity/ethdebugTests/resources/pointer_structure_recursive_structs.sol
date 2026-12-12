struct Node {
    uint256 value;
    uint256 extra;
    Node[] children;
}

struct Leaf {
    uint256 value;
    mapping(uint256 => Leaf) byKey;
}

contract C {
    Node tree;
    Leaf leaf;
}
// ----
// .resources.types | keys: [
//     "t_array$_t_struct$_Node_$10_storage_$dyn_storage",
//     "t_mapping$_t_uint256_$_t_struct$_Leaf_$18_storage_$",
//     "t_struct$_Leaf_$18_storage",
//     "t_struct$_Node_$10_storage",
//     "t_uint256"
// ]
// .resources.pointers | keys: [
//     "storage-t_array$_t_struct$_Node_$10_storage_$dyn_storage",
//     "storage-t_mapping$_t_uint256_$_t_struct$_Leaf_$18_storage_$",
//     "storage-t_struct$_Leaf_$18_storage",
//     "storage-t_struct$_Node_$10_storage",
//     "storage-t_uint256"
// ]
// .resources.pointers.storage-t_array$_t_struct$_Node_$10_storage_$dyn_storage.for.group[1].in.list.is | compact: {
//     "define": {
//         "slot | compact": "~sum(data, ~product(index, 0x03))"
//     },
//     "in": {
//         "template": "storage-t_struct$_Node_$10_storage",
//         "yields": {
//             "extra": "item-extra",
//             "value": "item-value"
//         }
//     }
// }
// .resources.pointers.storage-t_mapping$_t_uint256_$_t_struct$_Leaf_$18_storage_$.for.in | compact: {
//     "template": "storage-t_struct$_Leaf_$18_storage",
//     "yields": {
//         "byKey": "value-byKey",
//         "value": "value-value"
//     }
// }
// .resources.pointers.storage-t_struct$_Leaf_$18_storage.for.group[1].name: byKey
// .resources.pointers.storage-t_struct$_Leaf_$18_storage.for.group[1].slot: {"~sum":["slot","0x01"]}
// .resources.pointers.storage-t_struct$_Node_$10_storage.for.group[2] | compact: {
//     "define": {
//         "slot | compact": "~sum(slot, 0x02)"
//     },
//     "in": {
//         "template": "storage-t_array$_t_struct$_Node_$10_storage_$dyn_storage"
//     }
// }
