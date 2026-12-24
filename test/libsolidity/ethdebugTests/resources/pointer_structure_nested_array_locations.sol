contract C {
    function inspect(uint16[2][3] calldata fixedValues, bytes[][2] calldata blobs) external pure {
        uint16[2][3] memory fixedCopy = fixedValues;
        bytes[][2] memory blobCopy = blobs;
        fixedCopy;
        blobCopy;
    }
}
// ----
// .resources.pointers | keys: [
//     "calldata-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage",
//     "calldata-t_array$_t_array$_t_uint16_$2_storage_$3_storage",
//     "calldata-t_array$_t_bytes_storage_$dyn_storage",
//     "calldata-t_array$_t_uint16_$2_storage",
//     "calldata-t_bytes_storage",
//     "calldata-t_uint16",
//     "memory-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage",
//     "memory-t_array$_t_array$_t_uint16_$2_storage_$3_storage",
//     "memory-t_array$_t_bytes_storage_$dyn_storage",
//     "memory-t_array$_t_uint16_$2_storage",
//     "memory-t_bytes_storage",
//     "memory-t_uint16"
// ]
// .resources.pointers.memory-t_array$_t_array$_t_uint16_$2_storage_$3_storage.for.group[0].in.list.count: 0x03
// .resources.pointers.memory-t_array$_t_array$_t_uint16_$2_storage_$3_storage.for.group[0].in.list.is.group[0].offset: {"~sum":["data",{"~product":["index","0x20"]}]}
// .resources.pointers.memory-t_array$_t_array$_t_uint16_$2_storage_$3_storage.for.group[0].in.list.is.group[1].define.offset: {"~read":"item-address"}
// .resources.pointers.memory-t_array$_t_array$_t_uint16_$2_storage_$3_storage.for.group[0].in.list.is.group[1].in.template: memory-t_array$_t_uint16_$2_storage
// .resources.pointers.calldata-t_array$_t_array$_t_uint16_$2_storage_$3_storage.for.group[0].in.list.count: 0x03
// .resources.pointers.calldata-t_array$_t_array$_t_uint16_$2_storage_$3_storage.for.group[0].in.list.is.define.offset: {"~sum":["data",{"~product":["index","0x40"]}]}
// .resources.pointers.calldata-t_array$_t_array$_t_uint16_$2_storage_$3_storage.for.group[0].in.list.is.in.template: calldata-t_array$_t_uint16_$2_storage
// .resources.pointers.memory-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage.for.group[0].in.list.count: 0x02
// .resources.pointers.memory-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage.for.group[0].in.list.is.group[1].define.offset: {"~read":"item-address"}
// .resources.pointers.memory-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage.for.group[0].in.list.is.group[1].in.template: memory-t_array$_t_bytes_storage_$dyn_storage
// .resources.pointers.calldata-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage.for.group[0].in.list.count: 0x02
// .resources.pointers.calldata-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage.for.group[0].in.list.is.group[0].offset: {"~sum":["data",{"~product":["index","0x20"]}]}
// .resources.pointers.calldata-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage.for.group[0].in.list.is.group[1].define.offset: {"~sum":["data",{"~read":"item-address"}]}
// .resources.pointers.calldata-t_array$_t_array$_t_bytes_storage_$dyn_storage_$2_storage.for.group[0].in.list.is.group[1].in.template: calldata-t_array$_t_bytes_storage_$dyn_storage
