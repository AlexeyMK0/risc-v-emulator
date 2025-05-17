#pragma once

#include <optional>
#include <array>

#include "Defines.h"
#include "Constants.h"

namespace emulator {

class CacheCounter {
 public:
    using IndexT = short;
    struct RetCounterVal {
        IndexT index;
        std::optional<CacheTag> prev_tag;
    };
    IndexT GetIndex(CacheTag tag);
    RetCounterVal Insert(CacheTag tag);
    bool ContainsInCache(CacheTag tag);
};

class LRUCounter : public CacheCounter {
    static constexpr time_t StartTime = 0;
    struct Line {
        CacheTag tag;
        time_t use_time;
    };
 public:
    static constexpr IndexT Size = constants::CACHE_WAY;
    LRUCounter() {
        lines_.fill({.tag = 0, .use_time = StartTime});
    }
    static constexpr IndexT EndIndex() {
        return Size;
    }
    void UpdateUse(IndexT ind) {
        if (ind == EndIndex()) {
            return;
        }
        ++cur_time_;
        lines_[ind].use_time = cur_time_;
    }
    IndexT GetIndex(CacheTag tag) {
        CacheIndex ind = FindTag(tag);
        UpdateUse(ind);
        return ind;
    }
    bool ContainsInCache(CacheTag tag) {
        return FindTag(tag) != EndIndex();
    }
    std::optional<CacheTag> GetTag(CacheIndex index) const {
        if (!LineIsValid(index)) {
            return std::nullopt;
        }
        return lines_[index].tag;
    }
    #ifdef ADD_DEBUG_PRINT
    void PrintCell(CacheIndex index) const {
        Println(index);
        if (LineIsValid(index)) {
            Println(lines_[index].use_time, "use_time");
            Println(lines_[index].tag, "tag");
        }
    }
    #endif
    // returns tag 
    RetCounterVal Insert(CacheTag tag) {
        if (IndexT ind = FindTag(tag); ind != EndIndex()) {
            UpdateUse(ind);
            return RetCounterVal{.index = ind, .prev_tag = std::nullopt};
        }
        IndexT ind = GetNextCellToReplace();
        if (LineIsValid(ind)) {
            RetCounterVal ret_val = RetCounterVal{
                .index = ind, .prev_tag = lines_[ind].tag
            };
            CreateNew(tag, ind);
            return ret_val;
        } else {
            CreateNew(tag, ind);
            return RetCounterVal {
                .index = ind, .prev_tag = std::nullopt };
        }
    }
 private:
    void CreateNew(CacheTag tag, IndexT ind) {
        lines_[ind] = {.tag = tag, .use_time = ++cur_time_};
    }
    IndexT FindTag(CacheTag tag) const {
        for (IndexT i = 0; i < Size; ++i) {
            if (LineIsValid(i) && lines_[i].tag == tag) {
                return i;
            }
        }
        return EndIndex();
    }
    IndexT GetNextCellToReplace() const {
        IndexT ind_with_least_time = 0;
        for (IndexT i = 0; i < Size; ++i) {
            if (!LineIsValid(i)) {
                return i;
            }
            if (lines_[ind_with_least_time].use_time > lines_[i].use_time) {
                ind_with_least_time = i;
            }
        }
        return ind_with_least_time;
    }
    bool LineIsValid(IndexT ind) const {
        return lines_[ind].use_time != StartTime;
    }
    std::array<Line, Size> lines_;
    time_t cur_time_ = StartTime;
};

class BitLRUCounter : public CacheCounter {
    struct Line {
        CacheTag tag;
    };
 public:
    static constexpr IndexT Size = constants::CACHE_WAY;
    BitLRUCounter() {
        lines_.fill({.tag = 0});
        flag_ = 0;
        is_valid_ = 0;
    }
    static constexpr IndexT EndIndex() {
        return Size;
    }
    void UpdateUse(IndexT ind) {
        if (ind == EndIndex()) {
            return;
        }
        flag_[ind] = true;
        if (flag_.all()) {
            flag_ = 0;
            flag_[ind] = true;
        }
    }
    bool ContainsInCache(CacheTag tag) {
        return FindTag(tag) != EndIndex();
    }
    IndexT GetIndex(CacheTag tag) {
        CacheIndex ind = FindTag(tag);
        UpdateUse(ind);
        return ind;
    }
    #ifdef ADD_DEBUG_PRINT
    void PrintCell(CacheIndex index) const {
        Println(index);
        if (LineIsValid(index)) {
            Println(flag_[index], "flag");
            Println(lines_[index].tag, "tag");
        }
    }
    #endif
    std::optional<CacheTag> GetTag(CacheIndex index) const {
        if (!LineIsValid(index)) {
            return std::nullopt;
        }
        return lines_[index].tag;
    }
    // returns tag 
    RetCounterVal Insert(CacheTag tag) {
        if (IndexT ind = FindTag(tag); ind != EndIndex()) {
            UpdateUse(ind);
            return RetCounterVal {
                .index = ind, .prev_tag = std::nullopt };
        }
        IndexT ind = GetNextCellToReplace();
        if (LineIsValid(ind)) {
            RetCounterVal ret_val = RetCounterVal{
                .index = ind, .prev_tag = lines_[ind].tag };
            CreateNew(tag, ind);
            return ret_val;
        } else {
            CreateNew(tag, ind);
            return RetCounterVal {
                .index = ind, .prev_tag = std::nullopt };
        }
    }
 private:
    void CreateNew(CacheTag tag, IndexT ind) {
        lines_[ind] = {.tag = tag };
        is_valid_[ind] = true;
        UpdateUse(ind);
    }
    IndexT FindTag(CacheTag tag) const {
        for (IndexT i = 0; i < Size; ++i) {
            if (LineIsValid(i) && lines_[i].tag == tag) {
                return i;
            }
        }
        return EndIndex();
    }
    IndexT GetNextCellToReplace() const {
        IndexT ind_with_least_time = 0;
        if (flag_.all()) {
            return 0;
        }
        for (IndexT i = 0; i < Size; ++i) {
            if (!LineIsValid(i)) {
                return i;
            }
            if (flag_[i] == 0 && flag_[ind_with_least_time] == 1) {
                ind_with_least_time = i;
            }
        }
        return ind_with_least_time;
    }
    bool LineIsValid(IndexT ind) const {
        return is_valid_[ind];
    }
    std::bitset<Size> is_valid_;
    std::bitset<Size> flag_;
    std::array<Line, Size> lines_;
};

} // namespace emulator