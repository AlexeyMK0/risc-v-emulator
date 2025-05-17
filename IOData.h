#pragma once

#include <string_view>

namespace emulator {

struct InputData {
    std::string_view file_name;
};

struct OutputData {
    std::string_view file_name;
    size_t begin_address;
    size_t size;
};

} // namespace emulator