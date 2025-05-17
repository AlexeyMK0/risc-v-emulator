#pragma once

#include <bitset>
#include <array>

#include "Defines.h"
#include "Constants.h"
#include "Memory.h"
#include "CacheCounter.h"
#include "AddressUtils.h"

namespace emulator {

// using CacheTag = std::bitset<constants::CACHE_TAG_LEN>;

struct CacheLine {
    CacheLineData data;
};

// using CacheLine = CacheLineArrData;

struct CacheBlock {
    CacheLine lines[constants::CACHE_WAY];
};

template<typename CounterT>
class Cache {
 public:
    #ifdef ADD_DEBUG_PRINT
    void PrintTags(CacheIndex ind) {
        for (int i = 0; i < constants::CACHE_WAY; ++i) {
            counters_[ind].PrintCell(i);
            Println("");
        }
    }
    #endif
    // using CounterT = BitLRUCounter;
    Cache(Memory* mem_ptr)
        : mem_ptr_{mem_ptr} {}
    Word ReadWord(Address addr) {
        Byte* first_byte_addr = GetFirstByteAddr(DecomposeAddress(addr));
        return *reinterpret_cast<Word*>(first_byte_addr);
    }
    HalfWord ReadHalfWord(Address addr) {
        Byte* first_byte_addr = GetFirstByteAddr(DecomposeAddress(addr));
        return *reinterpret_cast<HalfWord*>(first_byte_addr);
    }
    Byte ReadByte(Address addr) {
        Byte* first_byte_addr = GetFirstByteAddr(DecomposeAddress(addr));
        return *first_byte_addr;
    }
    void WriteByte(Address addr, Byte byte) {
        Byte* first_byte_addr = GetFirstByteAddr(DecomposeAddress(addr));
        *first_byte_addr = byte;
    }
    void WriteHalfWord(Address addr, HalfWord half_word) {
        Byte* first_byte_addr = GetFirstByteAddr(DecomposeAddress(addr));
        *reinterpret_cast<HalfWord*>(first_byte_addr) = half_word;
    }
    void WriteWord(Address addr, Word word) {
        Byte* first_byte_addr = GetFirstByteAddr(DecomposeAddress(addr));
        *reinterpret_cast<Word*>(first_byte_addr) = word;
    }
    void SyncWithMemory() {
        for (CacheIndex index = 0; index < constants::CACHE_SET_COUNT; ++index) {
            auto& cur_lines = blocks_[index].lines;
            for (BlockWayIndexT i = 0; i < constants::CACHE_WAY; ++i) {
                auto tag_opt = counters_[index].GetTag(i);
                if (tag_opt.has_value()) {
                    SendLineToMemory(cur_lines[i], CreateAddress(*tag_opt, index));
                }
            }
        }
    }
    bool LastIsMiss() const { return last_is_miss_; }
 private:
    using BlockWayIndexT = CounterT::IndexT;
    bool ContainsInCache(const AddressComponents& comps) {
        using IndexT = CounterT::IndexT;
        auto& cur_counter = counters_[comps.index];
        return cur_counter.ContainsInCache(comps.tag);
    }
    void LoadFromMemory(const AddressComponents& comps) {
        auto& cur_block = blocks_[comps.index];
        auto& cur_counter = counters_[comps.index];
        auto remove_data = cur_counter.Insert(comps.tag);
        if (remove_data.prev_tag.has_value()) {
            auto& line = blocks_[comps.index].lines[remove_data.index];
            SendLineToMemory(line, CreateAddress(*remove_data.prev_tag, comps.index));
        }
        ReadLineToBlock(comps, remove_data.index);
    }
    void ReadLineToBlock(const AddressComponents& comps, BlockWayIndexT way_ind) {
        Address line_addr = CreateAddress(comps.tag, comps.index);
        auto& cur_block = blocks_[comps.index];
        auto& cur_data = cur_block.lines[way_ind].data;
        DataSequence data = mem_ptr_->GetLine(comps);
        std::copy(data, data + constants::CACHE_LINE_SIZE, cur_data);
    }
    void SendLineToMemory(const CacheLine& line, Address addr) {
        mem_ptr_->WriteSome(addr, line.data, constants::CACHE_LINE_SIZE);
    }
    Byte* GetFirstByteAddr(const AddressComponents& addr_comp) {
        last_is_miss_ = false;
        if (!ContainsInCache(addr_comp)) {            
            last_is_miss_ = true;
            LoadFromMemory(addr_comp);
        }
        Byte* first_byte_addr = GetFirstByteAddr_impl(addr_comp);
        return first_byte_addr;
    }
    Byte* GetFirstByteAddr_impl(const AddressComponents& comps) {
        auto& cur_block = blocks_[comps.index];
        auto& cur_counter = counters_[comps.index];
        auto& cur_line = cur_block.lines[cur_counter.GetIndex(comps.tag)];
        return cur_line.data + comps.offset;
    }
 private:
    bool last_is_miss_ = false;
    std::array<CounterT, constants::CACHE_SET_COUNT> counters_;
    std::array<CacheBlock, constants::CACHE_SET_COUNT> blocks_;
    Memory* mem_ptr_;
};

} // namespace emulator