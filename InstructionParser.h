#pragma once

#include "Defines.h"
#include "BitUtils.h"

namespace emulator {
    
struct R_Type_data {
    Register rd, rs1, rs2;
    R_Type_data(Register reg) {
        rd = bit_utils::GetBitsShifted(reg, 7, 12);
        rs1 = bit_utils::GetBitsShifted(reg, 15, 20);
        rs2 = bit_utils::GetBitsShifted(reg, 20, 25);
    }
};

struct I_Type_data {
    Register rd, rs1;
    Register imm;
    I_Type_data(Register reg) {
        rd = bit_utils::GetBitsShifted(reg, 7, 12);
        rs1 = bit_utils::GetBitsShifted(reg, 15, 20);
        imm = bit_utils::GetBitsShifted(reg, 20, 32);
    }
};

struct U_Type_data {
    Register rd;
    Register imm;
    U_Type_data(Register reg) {
        rd = bit_utils::GetBitsShifted(reg, 7, 12);
        imm = bit_utils::GetBitsShifted(reg, 12, 32);
    }
};

struct S_Type_data {
    Register rs1, rs2;
    Register imm;
    S_Type_data(Register reg) {
        rs1 = bit_utils::GetBitsShifted(reg, 15, 20);
        rs2 = bit_utils::GetBitsShifted(reg, 20, 25);
        imm = (bit_utils::GetBitsShifted(reg, 25, 32) << 5) | bit_utils::GetBitsShifted(reg, 7, 12);
    }
};

// who the hell made it >:(
struct JAL_data {
    Register imm;
    Register rd;
    JAL_data(Register reg) {
        rd = bit_utils::GetBitsShifted(reg, 7, 12);
        Register imm_source = bit_utils::GetBitsShifted(reg, 12, 32);
        // bit_utils::PrintBits(imm_source);
        imm = 0;
        imm |= bit_utils::GetBit(imm_source, 19);
        imm <<= 8;
        imm |= bit_utils::GetFirstBits(imm_source, 8);
        imm <<= 1;
        imm |= bit_utils::GetBit(imm_source, 8);
        imm <<= 10;
        imm |= bit_utils::GetBitsShifted(imm_source, 9, 19);
        imm <<= 1;
    }
};

struct B_Type_data {
    Register imm;
    Register rs1, rs2;
    B_Type_data(Register reg) {
        imm = 0;
        imm |= bit_utils::GetBit(reg, 31);
        imm <<= 1;
        imm |= bit_utils::GetBit(reg, 7);
        imm <<= 6;
        imm |= bit_utils::GetBitsShifted(reg, 25, 31);
        imm <<= 4;
        imm |= bit_utils::GetBitsShifted(reg, 8, 12);
        imm <<= 1;

        rs1 = bit_utils::GetBitsShifted(reg, 15, 20);
        rs2 = bit_utils::GetBitsShifted(reg, 20, 25);
    }
};

}