#include <bit>
#include <bitset>

#include "Constants.h"

namespace emulator {

using Byte = std::byte;
using HalfWord = uint16_t;
using Word = uint32_t;
using Address = Word;
using Register = uint32_t;
using CacheTag = uint16_t;
using CacheIndex = uint16_t;
using CacheOffset = uint16_t;
using CacheLineData = Byte[constants::CACHE_LINE_SIZE];
using DataSequence = Byte*;
using RateT = double;


#ifndef R_TYPE_MASK
#define R_TYPE_MASK(func7, func3, opcode) #func7"**********"#func3"*****"#opcode;
#endif
#ifndef I_TYPE_MASK
#define I_TYPE_MASK(func3, opcode) #func3"*****"#opcode;
#endif

} // namespace emulator