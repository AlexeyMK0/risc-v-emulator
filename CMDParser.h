#pragma once 

#include <string_view>
#include <stdlib.h>
#include <optional>
#include <cstring>

#include "IOData.h"

namespace CMD {

struct ParseResult {
    bool is_good;
    emulator::InputData input_data;
    std::optional<emulator::OutputData> output_data;
};

ParseResult Parse(int arr_size, char** arr);

} // namespace CMD