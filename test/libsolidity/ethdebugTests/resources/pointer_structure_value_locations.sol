type Price is uint64;
enum Color { Red, Green }

contract C {
    uint16 transient temporary;
    Price price;
    Color color;
    function () external callback;
    function () internal internalCallback;
}
// ====
// EVMVersion: >=cancun
// ----
// .resources.pointers | keys: [
//     "storage-t_enum$_Color_$6",
//     "storage-t_function_external_nonpayable$__$returns$__$",
//     "storage-t_function_internal_nonpayable$__$returns$__$",
//     "storage-t_userDefinedValueType$_Price_$3",
//     "transient-t_uint16"
// ]
// .resources.pointers.transient-t_uint16 | compact: {
//     "expect": [
//         "slot",
//         "offset"
//     ],
//     "for": {
//         "length": "0x02",
//         "location": "transient",
//         "name": "value",
//         "offset | compact": "~difference(0x1e, offset)",
//         "slot": "slot"
//     }
// }
