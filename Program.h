#pragma once

#include <iostream>
#include <cstdint>
#include <bit>
#include <fstream>
#include <string>
#include <cmath>

#include "Constants.h"
#include "Defines.h"
#include "Memory.h"
#include "CPU.h"
#include "IOData.h"

namespace emulator {

struct EmulateResult {
   RateT total_hit_rate = 0;
   RateT insrt_hit_rate = 0;
   RateT data_hit_rate = 0;
};
// struct EmulateResult {
//    size_t total_cache_queries = 0;
//    size_t insrt_queries = 0;
//    size_t data_queries = 0;
//    size_t insrt_hit = 0;
//    size_t data_hit = 0;
// };

template<typename CPU_T>
class Program {
   static constexpr int RA_REGISTER = 1;
   void PrintStats() const {
      // Println(cpu_.TotalQueiries(), "cpu_.TotalQueiries()");
      // Println(cpu_.TotalInstrQueries(), "cpu_.TotalInstrQueries()");
      // Println(cpu_.TotalDataQueries(), "cpu_.TotalDataQueries()");
      // Println(cpu_.InstuctionHit(), "cpu_.InstuctionHit()");
      // Println(cpu_.DataHit(), "cpu_.DataHit()");
   }
 public:
   Program() : cpu_{&memory_} {}
   void ReadData(const InputData& input_data) {
      std::ifstream fin;
      fin.open(std::string(input_data.file_name), std::ios::binary);
      ReadRegisters(fin);
      end_of_execution_reg_ = cpu_.ReadReg(RA_REGISTER);
      ReadMemory(fin);
      fin.close();
   }
   EmulateResult Emulate() {
      while(!cpu_.IsEnd() && cpu_.GetPc() != end_of_execution_reg_) {
         cpu_.ExecuteCommand();
      }
      cpu_.SyncMemory();
      PrintStats();
      return CalcResult();
      // return EmulateResult{
      //    .total_cache_queries = cpu_.TotalQueiries(),
      //    .insrt_queries = cpu_.TotalInstrQueries(),
      //    .data_queries = cpu_.TotalDataQueries(),
      //    .insrt_hit = cpu_.InstuctionHit(),
      //    .data_hit = cpu_.DataHit(),
      // };
   }
   void WriteData(const OutputData& output_data) const {
      std::ofstream fout;
      fout.open(std::string(output_data.file_name), std::ios::binary);
      WriteRegisters(fout);
      memory_.WriteData(fout, output_data.begin_address, output_data.size);
      fout.close();
   }
 private:
   void ReadRegisters(std::istream& in) {
      Register regs_t[CPU_T::REGISTER_COUNT];
      in.read((char*)regs_t, CPU_T::REGISTER_COUNT * sizeof(Register));
      cpu_.SetPc(regs_t[0]);
      for (int i = 1; i < CPU_T::REGISTER_COUNT; ++i) {
         cpu_.SetReg(i, regs_t[i]);
      }
      end_of_execution_reg_ = regs_t[1];
   }
   void WriteRegisters(std::ofstream& out) const {
      Register regs_t[CPU_T::REGISTER_COUNT];
      regs_t[0] = cpu_.GetPc();
      for (int i = 1; i < CPU_T::REGISTER_COUNT; ++i) {
         regs_t[i] = cpu_.ReadReg(i);
      }
      out.write((char*)regs_t, sizeof(Register) * CPU_T::REGISTER_COUNT);
   }
   void ReadMemory(std::istream& in) {
      while(in.peek() != EOF) {
         Word begin_addr;
         Word frame_size;
         in.read((char*)&begin_addr, sizeof(Word));
         in.read((char*)&frame_size, sizeof(Word));
         memory_.ReadBytesFromStream(in, begin_addr, frame_size);
      }
   }
   RateT CalcRate(size_t numerator, size_t denominator) {
      RateT res = RateT(numerator) * 100.f / RateT(denominator);
      if (res != res) {
         res = std::nanf("1");
      }
      return res;
   }
   EmulateResult CalcResult() {
      RateT instr_hit = CalcRate(cpu_.InstuctionHit(), cpu_.TotalInstrQueries());
      RateT data_hit = CalcRate(cpu_.DataHit(),  cpu_.TotalDataQueries());
      RateT total_hit = CalcRate(cpu_.DataHit() + cpu_.InstuctionHit(), cpu_.TotalQueiries());
      // float instr_hit = float(cpu_.InstuctionHit()) / float(cpu_.TotalInstrQueries());
      // float data_hit = float(cpu_.DataHit()) / float(cpu_.TotalDataQueries());
      // float total_hit = float(cpu_.DataHit() + cpu_.InstuctionHit()) / float(cpu_.TotalQueiries());
      return EmulateResult {
         .total_hit_rate = total_hit,
         .insrt_hit_rate = instr_hit,
         .data_hit_rate = data_hit,
      };
   }
 private:
   Register end_of_execution_reg_;
   Memory memory_;
   CPU_T cpu_;
};

} // namespace emulator