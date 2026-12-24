struct Point { uint8 x; int16 y; }
struct Record { Point point; uint16[] values; string text; bytes4 tag; }
contract C {
    Record stored;

    function inspect(Record calldata input) external pure returns (Record memory) {
        return input;
    }
}
// ----
// .resources.pointers | keys: [
//     "calldata-t_array$_t_uint16_$dyn_storage",
//     "calldata-t_bytes4",
//     "calldata-t_int16",
//     "calldata-t_string_storage",
//     "calldata-t_struct$_Point_$6_storage",
//     "calldata-t_struct$_Record_$17_storage",
//     "calldata-t_uint16",
//     "calldata-t_uint8",
//     "memory-t_array$_t_uint16_$dyn_storage",
//     "memory-t_bytes4",
//     "memory-t_int16",
//     "memory-t_string_storage",
//     "memory-t_struct$_Point_$6_storage",
//     "memory-t_struct$_Record_$17_storage",
//     "memory-t_uint16",
//     "memory-t_uint8",
//     "storage-t_array$_t_uint16_$dyn_storage",
//     "storage-t_bytes4",
//     "storage-t_int16",
//     "storage-t_string_storage",
//     "storage-t_struct$_Point_$6_storage",
//     "storage-t_struct$_Record_$17_storage",
//     "storage-t_uint16",
//     "storage-t_uint8"
// ]
// .resources.pointers.memory-t_struct$_Record_$17_storage | compact: {
//     "expect": [
//         "offset"
//     ],
//     "for": {
//         "group": [
//             {
//                 "group": [
//                     {
//                         "length": "0x20",
//                         "location": "memory",
//                         "name": "point-address",
//                         "offset": "offset"
//                     },
//                     {
//                         "define": {
//                             "offset | compact": "~read(point-address)"
//                         },
//                         "in": {
//                             "template": "memory-t_struct$_Point_$6_storage",
//                             "yields": {
//                                 "x": "point-x",
//                                 "y": "point-y"
//                             }
//                         }
//                     }
//                 ]
//             },
//             {
//                 "group": [
//                     {
//                         "length": "0x20",
//                         "location": "memory",
//                         "name": "values-address",
//                         "offset | compact": "~sum(offset, 0x20)"
//                     },
//                     {
//                         "define": {
//                             "offset | compact": "~read(values-address)"
//                         },
//                         "in": {
//                             "template": "memory-t_array$_t_uint16_$dyn_storage",
//                             "yields": {
//                                 "item": "values-item",
//                                 "length": "values-length"
//                             }
//                         }
//                     }
//                 ]
//             },
//             {
//                 "group": [
//                     {
//                         "length": "0x20",
//                         "location": "memory",
//                         "name": "text-address",
//                         "offset | compact": "~sum(offset, 0x40)"
//                     },
//                     {
//                         "define": {
//                             "offset | compact": "~read(text-address)"
//                         },
//                         "in": {
//                             "template": "memory-t_string_storage",
//                             "yields": {
//                                 "data": "text-data",
//                                 "length": "text-length"
//                             }
//                         }
//                     }
//                 ]
//             },
//             {
//                 "length": "0x04",
//                 "location": "memory",
//                 "name": "tag",
//                 "offset | compact": "~sum(offset, 0x60)"
//             }
//         ]
//     }
// }
// .resources.pointers.calldata-t_struct$_Record_$17_storage | compact: {
//     "expect": [
//         "offset"
//     ],
//     "for": {
//         "group": [
//             {
//                 "define": {
//                     "offset": "offset"
//                 },
//                 "in": {
//                     "template": "calldata-t_struct$_Point_$6_storage",
//                     "yields": {
//                         "x": "point-x",
//                         "y": "point-y"
//                     }
//                 }
//             },
//             {
//                 "group": [
//                     {
//                         "length": "0x20",
//                         "location": "calldata",
//                         "name": "values-address",
//                         "offset | compact": "~sum(offset, 0x40)"
//                     },
//                     {
//                         "define": {
//                             "offset | compact": "~sum(offset, ~read(values-address))"
//                         },
//                         "in": {
//                             "template": "calldata-t_array$_t_uint16_$dyn_storage",
//                             "yields": {
//                                 "item": "values-item",
//                                 "length": "values-length"
//                             }
//                         }
//                     }
//                 ]
//             },
//             {
//                 "group": [
//                     {
//                         "length": "0x20",
//                         "location": "calldata",
//                         "name": "text-address",
//                         "offset | compact": "~sum(offset, 0x60)"
//                     },
//                     {
//                         "define": {
//                             "offset | compact": "~sum(offset, ~read(text-address))"
//                         },
//                         "in": {
//                             "template": "calldata-t_string_storage",
//                             "yields": {
//                                 "data": "text-data",
//                                 "length": "text-length"
//                             }
//                         }
//                     }
//                 ]
//             },
//             {
//                 "length": "0x04",
//                 "location": "calldata",
//                 "name": "tag",
//                 "offset | compact": "~sum(offset, 0x80)"
//             }
//         ]
//     }
// }
// .resources.pointers.memory-t_bytes4: {"expect":["offset"],"for":{"length":"0x04","location":"memory","name":"value","offset":"offset"}}
