#pragma once

#include "Defines.h"
#include "Constants.h"

namespace emulator {

struct AddressComponents {
    CacheTag tag;
    CacheIndex index;
    CacheOffset offset;    
};

CacheTag GetTag(Address addr);
CacheIndex GetIndex(Address addr);
CacheOffset GetOffset(Address addr);

AddressComponents DecomposeAddress(Address addr);
Address CreateAddress(AddressComponents addr);
Address CreateAddress(CacheTag tag, CacheIndex ind, CacheOffset offset = 0);

} // namespace emulator