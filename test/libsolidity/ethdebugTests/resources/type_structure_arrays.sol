contract C {
    uint16[8] packed;
    uint256[] values;
    uint256[2][] grid;
    bytes blob;
    string text;
}
// ----
// .resources.types | keys: [
//     "t_array$_t_array$_t_uint256_$2_storage_$dyn_storage",
//     "t_array$_t_uint16_$8_storage",
//     "t_array$_t_uint256_$2_storage",
//     "t_array$_t_uint256_$dyn_storage",
//     "t_bytes_storage",
//     "t_string_storage",
//     "t_uint16",
//     "t_uint256"
// ]
// .resources.pointers | keys: [
//     "storage-t_array$_t_array$_t_uint256_$2_storage_$dyn_storage",
//     "storage-t_array$_t_uint16_$8_storage",
//     "storage-t_array$_t_uint256_$2_storage",
//     "storage-t_array$_t_uint256_$dyn_storage",
//     "storage-t_bytes_storage",
//     "storage-t_string_storage",
//     "storage-t_uint16",
//     "storage-t_uint256"
// ]
// .resources.types.t_array$_t_array$_t_uint256_$2_storage_$dyn_storage.contains.type.id: t_array$_t_uint256_$2_storage
// .resources.types.t_array$_t_array$_t_uint256_$2_storage_$dyn_storage.count: <PATH NOT FOUND>
// .resources.types.t_array$_t_uint16_$8_storage | compact:
// {"contains | compact":"t_uint16","count":"0x08","kind":"array"}
// .resources.types.t_array$_t_uint256_$2_storage.contains.type.id: t_uint256
// .resources.types.t_array$_t_uint256_$2_storage.count: 0x02
// .resources.types.t_array$_t_uint256_$dyn_storage.contains.type.id: t_uint256
// .resources.types.t_array$_t_uint256_$dyn_storage.count: <PATH NOT FOUND>
// .resources.types.t_bytes_storage.kind: bytes
// .resources.types.t_bytes_storage.size: <PATH NOT FOUND>
// .resources.types.t_string_storage.kind: string
