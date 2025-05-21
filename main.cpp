#include <cstddef>
#include <iostream>
#include <format>
#include <optional>
#include <string>

#include "Program.h"
#include "CMDParser.h"
#include "Memory.h"
#include "CacheCounter.h"
#include "Cache.h"
#include "BitUtils.h"

void PrintRes(const char* name, std::optional<emulator::EmulateResult> res) {
    if (res) {
        std::cout << std::format("{:>11}\t{:8.5f}\t{:8.5f}\t{:8.5f}\n", name, res->total_hit_rate, res->insrt_hit_rate, res->data_hit_rate);
    } else {
        std::cout << std::format("{:>11}\tunsupported\tunsupported\tunsupported\n", name);
    }
}

void PrintEmulateResult(std::optional<emulator::EmulateResult> lru_res, std::optional<emulator::EmulateResult> bitlru_res) {
    printf("replacement\thit rate\thit rate (inst)\thit rate (data)\n");
    if (lru_res) {
        printf("        LRU\t%3.5f%%\t%3.5f%%\t%3.5f%%\n", lru_res->total_hit_rate, lru_res->insrt_hit_rate, lru_res->data_hit_rate);
    } else {
        printf("        LRU\tunsupported\tunsupported\tunsupported\n");
    }
    if (bitlru_res) {
        printf("      bpLRU\t%3.5f%%\t%3.5f%%\t%3.5f%%\n", bitlru_res->total_hit_rate, bitlru_res->insrt_hit_rate, bitlru_res->data_hit_rate);
    } else {
        printf("      bpLRU\tunsupported\tunsupported\tunsupported\n");
    }
}

int main(int argc, char** argv) {
    CMD::ParseResult res = CMD::Parse(argc - 1, argv + 1);
    if (!res.is_good) {
        std::cout << "Bad arguments";
        return 0;
    }
    using BitLRUCpu = emulator::CPU<emulator::Cache<emulator::BitLRUCounter>>;
    using LRUCpu = emulator::CPU<emulator::Cache<emulator::LRUCounter>>;
    emulator::Program<LRUCpu> prog_lru{};
    emulator::Program<BitLRUCpu> prog_bp_lru{};
    prog_lru.ReadData(res.input_data);
    prog_bp_lru.ReadData(res.input_data);
    auto emulate_lru = prog_lru.Emulate();
    auto emulate_bp_lru = prog_bp_lru.Emulate();
    PrintEmulateResult(emulate_lru, emulate_bp_lru);
    if (res.output_data) {
        // std::cout << "Output file: " << res.output_data->file_name << std::endl;
        // std::cout << "Begin address: " << res.output_data->begin_address << std::endl;
        // std::cout << "Size: " << res.output_data->size << std::endl;
        prog_lru.WriteData(*res.output_data);
    }
}