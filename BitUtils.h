#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace bit_utils {

uint64_t GetMask(uint16_t from, uint16_t to);
uint64_t GetMask(uint16_t sz);
uint64_t GetBits(uint64_t num, uint64_t from, uint64_t to);
uint64_t GetBitsShifted(uint64_t num, uint64_t from, uint64_t to);
uint64_t GetFirstBits(uint64_t num, uint64_t sz);
uint32_t Sext32(uint32_t num, uint32_t from, uint32_t to);
uint16_t CLZ_ull(uint64_t num);
// returns [0 ... 64]
uint16_t MSB_ull(uint64_t num);
bool GetBit(uint64_t num, uint16_t pos);
void PrintBits(uint64_t num);
void PrintBits(uint64_t num, const std::string& sign);
void PrintBits32(uint64_t num);
void PrintBits32(uint64_t num, const std::string& sign);
void PrintLastBits(uint64_t num, uint16_t sz);
bool SatisfyMask(uint64_t num, std::string_view mask);

} // namespace bit_utils 