#pragma once

#include <stdlib.h>
#include <istream>

#include "Constants.h"
#include "Defines.h"
#include "Cache.h"
#include "BitUtils.h"
#include "InstructionParser.h"

namespace emulator {


template<typename CacheT>
class CPU {
    // using CacheT = Cache;
    static constexpr char PC_POS = 0;
    struct Instructions {
        // i love my job 0_o
        // ...
        // .....
        static inline constexpr const char* LUI_MASK = "0110111";
        static Register Lui(CPU* cpu_ptr, Register instr) {
            U_Type_data data{instr};
            cpu_ptr->SetReg(data.rd, data.imm << 12);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* AUIPC_MASK = "0010111";
        static Register Auipc(CPU* cpu_ptr, Register instr) {
            U_Type_data data{instr};
            cpu_ptr->SetReg(data.rd, cpu_ptr->GetPc() + (data.imm << 12));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* ADDI_MASK = "000*****0010011";
        static Register Addi(CPU* cpu_ptr, Register instr) {
            I_Type_data data{instr};
            cpu_ptr->SetReg(data.rd, cpu_ptr->ReadReg(data.rs1) + bit_utils::Sext32(data.imm, 12, 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SLTI_MASK = "010*****0010011";
        static Register Slti(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            cpu.registers_[data.rd] = int32_t(cpu.ReadReg(data.rs1)) < int32_t(bit_utils::Sext32(data.imm, 12, 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SLTIU_MASK = "011*****0010011";
        static Register Sltiu(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) < uint32_t(bit_utils::Sext32(data.imm, 12, 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* XORI_MASK = "100*****0010011";
        static Register Xori(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) ^ uint32_t(bit_utils::Sext32(data.imm, 12, 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* ORI_MASK = "110*****0010011";
        static Register Ori(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) | uint32_t(bit_utils::Sext32(data.imm, 12, 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* ANDI_MASK = "111*****0010011";
        static Register Andi(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) & uint32_t(bit_utils::Sext32(data.imm, 12, 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SLLI_MASK = R_TYPE_MASK(0000000, 001, 0010011);
        static Register Slli(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            R_Type_data data{instr};
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) << data.rs2;
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SRLI_MASK = R_TYPE_MASK(0000000, 101, 0010011);
        static Register Srli(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            R_Type_data data{instr};
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) >> data.rs2;
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SRAI_MASK = R_TYPE_MASK(0100000, 101, 0010011);
        static Register Srai(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            R_Type_data data{instr};
            cpu.registers_[data.rd] = (int32_t)cpu.ReadReg(data.rs1) >> data.rs2;
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* ADD_MASK = R_TYPE_MASK(0000000, 000, 0110011);
        static Register Add(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) + cpu.ReadReg(data.rs2);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SUB_MASK = R_TYPE_MASK(0100000, 000, 0110011);
        static Register Sub(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) - cpu.ReadReg(data.rs2);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SLL_MASK = R_TYPE_MASK(0000000, 001, 0110011);
        static Register Sll(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) << bit_utils::GetFirstBits(cpu.ReadReg(data.rs2), 5);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        // aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
    
        static inline constexpr const char* SLT_MASK = R_TYPE_MASK(0000000, 010, 0110011);
        static Register Slt(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = int32_t(cpu.ReadReg(data.rs1)) < int32_t(cpu.ReadReg(data.rs2));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SLTU_MASK = R_TYPE_MASK(0000000, 011, 0110011);
        static Register Sltu(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = uint32_t(cpu.ReadReg(data.rs1)) < uint32_t(cpu.ReadReg(data.rs2));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* XOR_MASK = R_TYPE_MASK(0000000, 100, 0110011);
        static Register Xor(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) ^ cpu.ReadReg(data.rs2);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SRL_MASK = R_TYPE_MASK(0000000, 101, 0110011);
        static Register Srl(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            R_Type_data data{instr};
            cpu.SetReg(data.rd, cpu.ReadReg(data.rs1) >> bit_utils::GetFirstBits(cpu.ReadReg(data.rs2), 5));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SRA_MASK = R_TYPE_MASK(0100000, 101, 0110011);
        static Register Sra(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            R_Type_data data{instr};
            cpu.SetReg(data.rd, int32_t(cpu.ReadReg(data.rs1)) >> bit_utils::GetFirstBits(cpu.ReadReg(data.rs2), 5));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* OR_MASK = R_TYPE_MASK(0000000, 110, 0110011);
        static Register Or(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) | cpu.ReadReg(data.rs2);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* AND_MASK = R_TYPE_MASK(0000000, 111, 0110011);
        static Register And(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            cpu.registers_[data.rd] = cpu.ReadReg(data.rs1) & cpu.ReadReg(data.rs2);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* FENCE_MASK = "0000""****""****""00000""000""00000""00011""11";
        static Register Fence(CPU* cpu_ptr, Register instr) {
            // no op
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* FENCE_I_MASK = "00000""00""00000""00000""001""00000""00011""11";
        static Register Fence_i(CPU* cpu_ptr, Register instr) {
            // no op
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        // aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa

        static inline constexpr const char* ECALL_MASK = "00000000000000000000000001110011";
        static Register Ecall(CPU* cpu_ptr, Register instr) {
            cpu_ptr->is_end_ = true;
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* EBREAK_MASK = "00000000000100000000000001110011";
        static Register Ebreak(CPU* cpu_ptr, Register instr) {
            cpu_ptr->is_end_ = true;
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* LB_MASK = I_TYPE_MASK(000, 0000011);
        static Register Lb(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            uint32_t offset = bit_utils::Sext32(data.imm, 12, 32);
            Byte cache_val = cpu.ReadByteFromCache(cpu.ReadReg(data.rs1) + offset);
            Register val = bit_utils::Sext32(uint32_t(cache_val), 8, 32);
            cpu.SetReg(data.rd, val);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* LH_MASK = I_TYPE_MASK(001, 0000011);
        static Register Lh(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            uint32_t offset = bit_utils::Sext32(data.imm, 12, 32);
            HalfWord cache_val = cpu.ReadHalfFromCache(cpu.ReadReg(data.rs1) + offset);
            Register val = bit_utils::Sext32(cache_val, 16, 32);
            cpu.SetReg(data.rd, val);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* LW_MASK = I_TYPE_MASK(010, 0000011);
        static Register Lw(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            uint32_t offset = bit_utils::Sext32(data.imm, 12, 32);
            Register val = cpu.ReadFromCache(cpu.ReadReg(data.rs1) + offset);
            cpu.SetReg(data.rd, val);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* LBU_MASK = I_TYPE_MASK(100, 0000011);
        static Register Lbu(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            uint32_t offset = bit_utils::Sext32(data.imm, 12, 32);
            Byte cache_val = cpu.ReadByteFromCache(cpu.ReadReg(data.rs1) + offset);
            Register val = uint32_t(cache_val);
            cpu.SetReg(data.rd, val);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* LHU_MASK = I_TYPE_MASK(101, 0000011);
        static Register Lhu(CPU* cpu_ptr, Register instr) {
            CPU& cpu = *cpu_ptr;
            I_Type_data data{instr};
            uint32_t offset = bit_utils::Sext32(data.imm, 12, 32);
            HalfWord cache_val = cpu.ReadHalfFromCache(cpu.ReadReg(data.rs1) + offset);
            Register val = cache_val;
            cpu.SetReg(data.rd, val);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SB_MASK = I_TYPE_MASK(000, 0100011);
        static Register Sb(CPU* cpu_ptr, Register instr) {
            S_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            Address addr = cpu.ReadReg(data.rs1) + bit_utils::Sext32(data.imm, 12, 32);
            Byte value = (Byte)bit_utils::GetFirstBits(cpu.ReadReg(data.rs2), 8);
            cpu.WriteByteToCache(addr, value);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SH_MASK = I_TYPE_MASK(001, 0100011);
        static Register Sh(CPU* cpu_ptr, Register instr) {
            S_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            Address addr = cpu.ReadReg(data.rs1) + bit_utils::Sext32(data.imm, 12, 32);
            HalfWord value = bit_utils::GetFirstBits(cpu.ReadReg(data.rs2), 16);
            cpu.WriteHalfToCache(addr, value);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* SW_MASK = I_TYPE_MASK(010, 0100011);
        static Register Sw(CPU* cpu_ptr, Register instr) {
            S_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            Address addr = cpu.ReadReg(data.rs1) + bit_utils::Sext32(data.imm, 12, 32);
            Word value = cpu.ReadReg(data.rs2);
            cpu.WriteWordToCache(addr, value);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* JAL_MASK = "1101111";
        static Register Jal(CPU* cpu_ptr, Register instr) {
            JAL_data data {instr};
            cpu_ptr->SetReg(data.rd, cpu_ptr->GetPc() + constants::INSTRUCTION_LEN);
            return cpu_ptr->GetPc() + bit_utils::Sext32(data.imm, 21, 32);
        }
        static inline constexpr const char* JALR_MASK = I_TYPE_MASK(000, 1100111);
        static Register Jalr(CPU* cpu_ptr, Register instr) {
            I_Type_data data {instr};
            CPU& cpu = *cpu_ptr;
            Register t = cpu.GetPc() + constants::INSTRUCTION_LEN;
            cpu.SetPc((cpu.ReadReg(data.rs1) + bit_utils::Sext32(data.imm, 12, 32)) & bit_utils::GetMask(32));
            cpu.SetReg(data.rd, t);
            return cpu_ptr->GetPc();
        }
        static inline constexpr const char* BEQ_MASK = I_TYPE_MASK(000, 1100011);
        static Register Beq(CPU* cpu_ptr, Register instr) {
            B_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            if (cpu.ReadReg(data.rs1) == cpu.ReadReg(data.rs2)) {
                return cpu.GetPc() + bit_utils::Sext32(data.imm, 13, 32);
            }
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* BNE_MASK = I_TYPE_MASK(001, 1100011);
        static Register Bne(CPU* cpu_ptr, Register instr) {
            B_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            if (cpu.ReadReg(data.rs1) != cpu.ReadReg(data.rs2)) {
                return cpu.GetPc() + bit_utils::Sext32(data.imm, 13, 32);
            }
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* BLT_MASK = I_TYPE_MASK(100, 1100011);
        static Register Blt(CPU* cpu_ptr, Register instr) {
            B_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            if (int32_t(cpu.ReadReg(data.rs1)) < int32_t(cpu.ReadReg(data.rs2))) {
                return cpu.GetPc() + bit_utils::Sext32(data.imm, 13, 32);
            }
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* BGE_MASK = I_TYPE_MASK(101, 1100011);
        static Register Bge(CPU* cpu_ptr, Register instr) {
            B_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            if (int32_t(cpu.ReadReg(data.rs1)) >= int32_t(cpu.ReadReg(data.rs2))) {
                return cpu.GetPc() + bit_utils::Sext32(data.imm, 13, 32);
            }
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* BLTU_MASK = I_TYPE_MASK(110, 1100011);
        static Register Bltu(CPU* cpu_ptr, Register instr) {
            B_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            if (cpu.ReadReg(data.rs1) < cpu.ReadReg(data.rs2)) {
                return cpu.GetPc() + bit_utils::Sext32(data.imm, 13, 32);
            }
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* BGEU_MASK = I_TYPE_MASK(111, 1100011);
        static Register Bgeu(CPU* cpu_ptr, Register instr) {
            B_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            if (cpu.ReadReg(data.rs1) >= cpu.ReadReg(data.rs2)) {
                return cpu.GetPc() + bit_utils::Sext32(data.imm, 13, 32);
            }
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }

        static inline constexpr const char* MUL_MASK = R_TYPE_MASK(0000001, 000, 0110011);
        static Register Mul(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            int64_t res =  static_cast<int64_t>(cpu.ReadReg(data.rs1)) * static_cast<int64_t>(cpu.ReadReg(data.rs2));
            cpu.SetReg(data.rd, static_cast<uint32_t>(res));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* MULH_MASK = R_TYPE_MASK(0000001, 001, 0110011);
        static Register Mulh(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            int64_t res =  static_cast<int64_t>(cpu.ReadReg(data.rs1)) * static_cast<int64_t>(cpu.ReadReg(data.rs2));
            cpu.SetReg(data.rd, static_cast<uint32_t>(res >> 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* MULHSU_MASK = R_TYPE_MASK(0000001, 010, 0110011);
        static Register Mulhsu(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            int64_t res = static_cast<int64_t>(static_cast<int64_t>(cpu.ReadReg(data.rs1)) * static_cast<uint64_t>(cpu.ReadReg(data.rs2)));
            cpu.SetReg(data.rd, static_cast<uint32_t>(res >> 32));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* MULHU_MASK = R_TYPE_MASK(0000001, 011, 0110011);
        static Register Mulhu(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            uint64_t first = cpu.ReadReg(data.rs1);
            uint64_t second = cpu.ReadReg(data.rs2);
            uint64_t res = (first * second) >> 32;
            cpu.SetReg(data.rd, res);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* DIV_MASK = R_TYPE_MASK(0000001, 100, 0110011);
        static Register Div(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            int32_t first = cpu.ReadReg(data.rs1);
            int32_t second = cpu.ReadReg(data.rs2);
            int32_t res = first / second;
            cpu.SetReg(data.rd, static_cast<uint32_t>(res));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* DIVU_MASK = R_TYPE_MASK(0000001, 101, 0110011);
        static Register Divu(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            uint32_t first = cpu.ReadReg(data.rs1);
            uint32_t second = cpu.ReadReg(data.rs2);
            uint32_t res = first / second;
            cpu.SetReg(data.rd, res);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* REM_MASK = R_TYPE_MASK(0000001, 110, 0110011);
        static Register Rem(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            int32_t first = cpu.ReadReg(data.rs1);
            int32_t second = cpu.ReadReg(data.rs2);
            int32_t res = first % second;
            cpu.SetReg(data.rd, static_cast<uint32_t>(res));
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }
        static inline constexpr const char* REMU_MASK = R_TYPE_MASK(0000001, 111, 0110011);
        static Register Remu(CPU* cpu_ptr, Register instr) {
            R_Type_data data{instr};
            CPU& cpu = *cpu_ptr;
            uint32_t first = cpu.ReadReg(data.rs1);
            uint32_t second = cpu.ReadReg(data.rs2);
            uint32_t res = first / second;
            cpu.SetReg(data.rd, res);
            return cpu_ptr->GetPc() + constants::INSTRUCTION_LEN;
        }

        using OperMaskPair = std::pair<Register(*)(CPU*, Register), const char* const>;
        static constexpr std::array<OperMaskPair, 49> OPERATIONS = {
            std::make_pair(Lui, LUI_MASK), std::make_pair(Auipc, AUIPC_MASK), std::make_pair(Addi, ADDI_MASK), std::make_pair(Slti, SLTI_MASK),
            std::make_pair(Sltiu, SLTIU_MASK), std::make_pair(Xori, XORI_MASK), std::make_pair(Ori, ORI_MASK), std::make_pair(Andi, ANDI_MASK),
            std::make_pair(Slli, SLLI_MASK), std::make_pair(Srli, SRLI_MASK), std::make_pair(Srai, SRAI_MASK), std::make_pair(Add, ADD_MASK),
            std::make_pair(Sub, SUB_MASK), std::make_pair(Sll, SLL_MASK), std::make_pair(Slt, SLT_MASK), std::make_pair(Sltu, SLTU_MASK),
            std::make_pair(Xor, XOR_MASK), std::make_pair(Srl, SRL_MASK), std::make_pair(Sra, SRA_MASK), std::make_pair(Or, OR_MASK),
            std::make_pair(And, AND_MASK), std::make_pair(Fence, FENCE_MASK), std::make_pair(Fence_i, FENCE_I_MASK), 
            std::make_pair(Ecall, ECALL_MASK), std::make_pair(Ebreak, EBREAK_MASK),
            std::make_pair(Lb, LB_MASK), std::make_pair(Lh, LH_MASK), std::make_pair(Lw, LW_MASK), std::make_pair(Lbu, LBU_MASK),
            std::make_pair(Lhu, LHU_MASK), std::make_pair(Sb, SB_MASK), std::make_pair(Sh, SH_MASK), std::make_pair(Sw, SW_MASK),
            std::make_pair(Jal, JAL_MASK), std::make_pair(Jalr, JALR_MASK), std::make_pair(Beq, BEQ_MASK), std::make_pair(Bne, BNE_MASK),
            std::make_pair(Blt, BLT_MASK), std::make_pair(Bge, BGE_MASK), std::make_pair(Bltu, BLTU_MASK), std::make_pair(Bgeu, BGEU_MASK),
            std::make_pair(Mul, MUL_MASK), std::make_pair(Mulh, MULH_MASK), std::make_pair(Mulhsu, MULHSU_MASK), std::make_pair(Mulhu, MULHU_MASK),
            std::make_pair(Div, DIV_MASK), std::make_pair(Divu, DIVU_MASK), std::make_pair(Rem, REM_MASK), std::make_pair(Remu, REMU_MASK),
        };
        // impressive, very nice
    };

    void PrintStats() const {
        // std::cout << "Data: " << DataHit() << "/" << TotalDataQueries() << std::endl;
        // std::cout << "Instr: " << InstuctionHit() << "/" << TotalInstrQueries() << std::endl;
    }
 public:
    static constexpr int REGISTER_COUNT = 32;
    CPU(Memory* mem_ptr)
        : cache_{mem_ptr} {}
    Register ReadReg(int addr) const { return (addr != 0 ? registers_[addr] : 0); }
    Register GetPc() const { return registers_[PC_POS]; }
    void SetReg(int addr, Register value) { 
        if (addr == 0) {
            std::cerr << "Trying to set value to reg[0]" << std::endl;
            return;
        }
        registers_[addr] = value;
    }
    void SetPc(Register value) { registers_[PC_POS] = value; }
    void ReadNextCommand() {}
    void ExecuteCommand() {
        using bit_utils::SatisfyMask;
        Word cur_instr = ReadFromCache(GetPc(), true);
        for (auto [func, mask] : Instructions::OPERATIONS) {
            if (SatisfyMask(cur_instr, mask)) {
                registers_[PC_POS] = func(this, cur_instr);
                PrintStats();
                return;
            }
        }
        std::cerr << "Bad command\n";
        std::cerr << "PC: " << GetPc() << std::endl;
        std::cerr << "Cur instruction " << cur_instr << std::endl;
        is_end_ = true;
    }
    void SyncMemory() {
        cache_.SyncWithMemory();
    }
    bool IsEnd() const { return is_end_;}
    size_t TotalQueiries() const { return total_cache_queries_cnt; }
    size_t TotalInstrQueries() const { return instr_queries_cnt; }
    size_t TotalDataQueries() const { return data_queries_cnt; }
    size_t InstuctionHit() const { return insrt_hit_cnt; }
    size_t DataHit() const { return data_hit_cnt; }
 private:
    // 0 - data, 1 - instruction
    Word ReadFromCache(Address addr, bool is_instruction = false) {
        Word ret_val = cache_.ReadWord(addr);
        auto dec = DecomposeAddress(addr);
        UpdateHitCounters(is_instruction);
        return ret_val;
    }
    HalfWord ReadHalfFromCache(Address addr) {
        HalfWord ret_val = cache_.ReadHalfWord(addr);
        UpdateHitCounters(false);
        return ret_val;
    }
    Byte ReadByteFromCache(Address addr) {
        Byte ret_val = cache_.ReadByte(addr);
        UpdateHitCounters(false);
        return ret_val;
    }
    void WriteWordToCache(Address addr, Word value) {
        cache_.WriteWord(addr, value);
        UpdateHitCounters(false);
    }
    void WriteHalfToCache(Address addr, HalfWord value) {
        cache_.WriteHalfWord(addr, value);
        UpdateHitCounters(false);
    }
    void WriteByteToCache(Address addr, Byte byte) {
        cache_.WriteByte(addr, byte);
        UpdateHitCounters(false);
    }
    void UpdateHitCounters(bool is_instruction = false) {
        ++total_cache_queries_cnt;
        if (is_instruction) {
            ++instr_queries_cnt;
            if (!cache_.LastIsMiss()) {
                ++insrt_hit_cnt;
            }
        } else {
            ++data_queries_cnt;
            if (!cache_.LastIsMiss()) {
                ++data_hit_cnt;
            }
        }
    }
    // Every instruction returns pc_dif
 private:
    // pc, x1, x2... x31
    Register registers_[REGISTER_COUNT];
    size_t total_cache_queries_cnt = 0;
    size_t instr_queries_cnt = 0;
    size_t data_queries_cnt = 0;
    size_t insrt_hit_cnt = 0;
    size_t data_hit_cnt = 0;
    CacheT cache_;
    bool is_end_ = false;
};

} // namespace emulator