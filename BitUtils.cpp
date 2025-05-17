#include "BitUtils.h"

#include <iostream>
#include <format>

namespace bit_utils {

uint64_t GetMask(uint16_t from, uint16_t to) {
    uint16_t sz = to - from;
    return GetMask(sz) << from;
}
uint64_t GetMask(uint16_t sz) {
    if (sz >= 64) {
        return -1;
    }
    return (1ull << sz) - 1ull;
}

bool GetBit(uint64_t num, uint16_t pos) {
    return num & (1ull << pos);
}

uint64_t GetBits(uint64_t num, uint64_t from, uint64_t to) {
    return num & GetMask(from, to);
}

uint64_t GetBitsShifted(uint64_t num, uint64_t from, uint64_t to) {
    return GetBits(num, from, to) >> from;
}

uint64_t GetFirstBits(uint64_t num, uint64_t sz) {
    return num & GetMask(sz);
}

uint32_t Sext32(uint32_t num, uint32_t from, uint32_t to) {
    if (GetBit(num, from - 1)) {
        num |= GetMask(from, to);
    }
    return num;
}

uint16_t CLZ_ull(uint64_t num) {
    for (uint64_t i = 63; i + 1 > 0; --i) {
        if ((1ull << i) & num) {
            return 63 - i;
        }
    }
    return 64;
}

// returns [0 ... 64]
uint16_t MSB_ull(uint64_t num) {
    return 64ull - CLZ_ull(num);
}

void PrintBits(uint64_t num) {
    #ifdef ADD_DEBUG_PRINT
    std::string ans = std::format("{:064b}", num);
    // std::cout << ans.size() << " ";
    for (int i = 0; i < 64 / 4; ++i) {
        std::cout << ans.substr(i * 4, 4) << " ";
    }
    std::cout << std::endl;
    #endif
    // std::cout << ans.size() << " " << ans << std::endl;
}

void PrintBits(uint64_t num, const std::string& sign) {
    #ifdef ADD_DEBUG_PRINT
    std::cout << sign << std::endl;
    PrintBits(num);
    #endif
}
void PrintBits32(uint64_t num) {
    #ifdef ADD_DEBUG_PRINT
    std::string ans = std::format("{:032b}", num);
    // std::cout << ans.size() << " ";
    for (int i = 0; i < 32 / 4; ++i) {
        std::cout << ans.substr(i * 4, 4) << " ";
    }
    std::cout << std::endl;
    #endif
    // std::cout << ans.size() << " " << ans << std::endl;
}

void PrintBits32(uint64_t num, const std::string& sign) {
    #ifdef ADD_DEBUG_PRINT
    std::cout << sign << std::endl;
    PrintBits(num);
    #endif
}

void PrintLastBits(uint64_t num, uint8_t sz) {
    PrintBits(num & GetMask(sz));
}

/*
0 - 0
1 - 1
"*" - 0 or 1
0b00110 
 "0**10" -> true
*/
bool SatisfyMask(uint64_t num, std::string_view mask) {
    for (auto it = mask.rbegin(); it != mask.rend(); ++it, (num >>= 1)) {
        char c = *it;
        if (c != '0' && c != '1') {
            continue;
        }
        if ((num & 1) != (c - '0')) {
            return false;
        }
    }
    return true;
}

} // namespace bit_utils 