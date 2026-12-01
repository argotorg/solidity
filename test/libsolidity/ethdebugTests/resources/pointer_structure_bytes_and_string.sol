contract C {
    bytes blob;
    string text;
}
// ----
// .resources.types | keys: ["t_bytes_storage","t_string_storage"]
// .resources.pointers | keys: ["storage-t_bytes_storage","storage-t_string_storage"]
// .resources.pointers.storage-t_bytes_storage | compact: {
//     "expect": [
//         "slot"
//     ],
//     "for": {
//         "group": [
//             {
//                 "length": "0x01",
//                 "location": "storage",
//                 "name": "length-flag",
//                 "offset | compact": "~difference(~wordsize, 0x01)",
//                 "slot": "slot"
//             },
//             {
//                 "else": {
//                     "group": [
//                         {
//                             "location": "storage",
//                             "name": "long-length",
//                             "slot": "slot"
//                         },
//                         {
//                             "define": {
//                                 "length | compact": "~quotient(~difference(~read(long-length), 0x01), 0x02)"
//                             },
//                             "in": {
//                                 "define": {
//                                     "start | compact": "~keccak256(~wordsized(slot))"
//                                 },
//                                 "in": {
//                                     "length": "length",
//                                     "location": "storage",
//                                     "name": "data",
//                                     "slot": "start"
//                                 }
//                             }
//                         }
//                     ]
//                 },
//                 "if | compact": "~remainder(~sum(~read(length-flag), 0x01), 0x02)",
//                 "then": {
//                     "define": {
//                         "length | compact": "~quotient(~read(length-flag), 0x02)"
//                     },
//                     "in": {
//                         "length": "length",
//                         "location": "storage",
//                         "name": "data",
//                         "slot": "slot"
//                     }
//                 }
//             }
//         ]
//     }
// }
// .resources.pointers.storage-t_string_storage | same as: .resources.pointers.storage-t_bytes_storage
