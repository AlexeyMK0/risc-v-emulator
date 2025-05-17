#pragma once

#include <cstdint>

namespace constants {
    
constexpr inline int MEMORY_SIZE = 256 * 1024;  // in bytes
constexpr inline int ADDRESS_LEN = 18;          // log2(MEMORY_SIZE)
constexpr inline int CACHE_WAY = 4;
constexpr inline int CACHE_SET_COUNT = 32;
constexpr inline int CACHE_TAG_LEN = 8;

constexpr inline int MAIN_CACHE_BLOCKS_COUNT = 1 << CACHE_TAG_LEN;  // 256
constexpr inline int MAIN_CACHE_BLOCK_SIZE 
    = MEMORY_SIZE / MAIN_CACHE_BLOCKS_COUNT;                        // 1024 BYTES;

constexpr inline int CACHE_LINE_SIZE = MAIN_CACHE_BLOCK_SIZE / CACHE_SET_COUNT;    // 32 BYTES
constexpr inline int CACHE_OFFSET_LEN = 5;                              // log2(CACHE_LINE_SIZE)
constexpr inline int CACHE_INDEX_LEN = 5;                               // log2(CACHE_SET_COUNT)
constexpr inline int CACHE_LINE_COUNT = CACHE_SET_COUNT * CACHE_WAY;    // 128
constexpr inline int CACHE_SIZE = CACHE_LINE_SIZE * CACHE_LINE_COUNT;   // 4096 BYTES

constexpr inline uint32_t INSTRUCTION_LEN = 4;

} // namespace constants