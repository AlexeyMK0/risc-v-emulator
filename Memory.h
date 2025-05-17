#pragma once

#include <iostream>

#include "Constants.h"
#include "Defines.h"
#include "AddressUtils.h"

namespace emulator {

class Memory {
 public:
    DataSequence GetLine(const AddressComponents& comps) {
        return data_ + CreateAddress(comps.tag, comps.index);
    }
    Byte ReadByte(Address addr) const {
        return data_[addr];
    }
    HalfWord ReadHalfWord(Address addr) const {
        return *reinterpret_cast<const HalfWord*>(data_ + addr);
    }
    Word ReadWord(Address addr) const {
        return *reinterpret_cast<const Word*>(data_ + addr);
    }
    void WriteByte(Address addr, Byte byte) {
        data_[addr] = byte;
    }
    void WriteHalfWord(Address addr, HalfWord half_word) {
        reinterpret_cast<HalfWord&>(data_[addr]) = half_word;
    }
    void WriteWord(Address addr, Word word) {
        reinterpret_cast<Word&>(data_[addr]) = word;
    }
    void WriteSome(Address addr, const Byte* data, size_t len) {
        std::copy(data, data + len, data_ + addr);
    }
    void ReadBytesFromStream(std::istream& in, Address addr, size_t count) {
        in.read((char*)(data_ + addr), count * sizeof(Byte));
    }
    void WriteData(std::ostream& out, Address addr, size_t count) const {
        out.write((const char*)(data_ + addr), count * sizeof(Byte));
    }
 private:
    Byte data_[constants::MEMORY_SIZE];
};

} // namespace emulator