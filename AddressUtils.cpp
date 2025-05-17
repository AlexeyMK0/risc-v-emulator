#include "AddressUtils.h"
#include "BitUtils.h"

namespace emulator {

// [tag|index|offset]

CacheTag GetTag(Address addr) {
    return bit_utils::GetBitsShifted(addr
        , constants::ADDRESS_LEN - constants::CACHE_TAG_LEN
        , constants::ADDRESS_LEN
    );
}
CacheIndex GetIndex(Address addr) {
    return bit_utils::GetBitsShifted(addr
        , constants::CACHE_OFFSET_LEN
        , constants::CACHE_OFFSET_LEN + constants::CACHE_INDEX_LEN
    );
}
CacheOffset GetOffset(Address addr) {
    return bit_utils::GetBitsShifted(
        addr, 0, constants::CACHE_OFFSET_LEN
    );
}

AddressComponents DecomposeAddress(Address addr) {
    return AddressComponents
        {.tag = GetTag(addr), .index = GetIndex(addr), .offset = GetOffset(addr)};
}
Address CreateAddress(AddressComponents addr) {
    return CreateAddress(addr.tag, addr.index, addr.offset);
}
Address CreateAddress(CacheTag tag, CacheIndex ind, CacheOffset offset) {
    Address res = tag;
    return (((res << constants::CACHE_INDEX_LEN) | ind) << constants::CACHE_OFFSET_LEN) | offset;
}

} // namespace emulator