#include "CMDParser.h"

#include <filesystem>
#include <cctype>
#include <algorithm>
#include <cstdlib>

bool IsDigit(char c) {
    return std::isdigit(c);
}

bool FileExists(std::string_view sw) {
    namespace fs = std::filesystem;
    fs::path p{sw};
    return fs::exists(p);
}

bool IsNumber(std::string_view sw) {
    return std::find_if_not(sw.begin(), sw.end(), IsDigit) == sw.end();
}

using emulator::InputData;
using emulator::OutputData;

namespace CMD {

template<typename T>
struct ReturnResult {
    bool is_ok;
    int args_to_skip;
    T val;
};

ReturnResult<InputData> ParseInput(int arr_size, char** arr, int cur_ind) {
    ReturnResult<InputData> result;
    if (cur_ind >= arr_size) {
        result.is_ok = false;
        return result;
    }
    if (!FileExists(arr[cur_ind])) {
        result.is_ok = false;
        return result;
    }
    result.val.file_name = arr[cur_ind];
    result.args_to_skip = 1;
    result.is_ok = true;
    return result;
}

ReturnResult<OutputData> ParseOutput(int arr_size, char** arr, int cur_ind) {
    ReturnResult<OutputData> result;
    if (cur_ind >= arr_size - 2) {
        result.is_ok = false;
        return result;
    }
    auto& val_ref = result.val;
    val_ref.file_name = arr[cur_ind];
    if (!IsNumber(arr[cur_ind + 1])) {
        result.is_ok = false;
        return result;
    }
    val_ref.begin_address = std::strtol(arr[cur_ind + 1], nullptr, 10);
    if (!IsNumber(arr[cur_ind + 2])) {
        result.is_ok = false;
        return result;
    }
    val_ref.size = std::strtol(arr[cur_ind + 2], nullptr, 10);
    result.args_to_skip = 3;
    result.is_ok = true;
    return result;
}

ParseResult Parse(int arr_size, char** arr) {
    ParseResult parse_res;
    parse_res.is_good = false;
    int i = 0;
    while (i < arr_size) {
        if (std::strcmp(arr[i], "-o") == 0) {
            auto res = ParseOutput(arr_size, arr, i + 1);
            if (!res.is_ok) {
                parse_res.is_good = false;
                return parse_res;
            }
            parse_res.output_data = res.val;
            i += res.args_to_skip;
        } else if (std::strcmp(arr[i], "-i") == 0) {
            auto res = ParseInput(arr_size, arr, i + 1);
            if (!res.is_ok) {
                parse_res.is_good = false;
                return parse_res;
            }
            parse_res.is_good = true;
            parse_res.input_data = res.val;
            i += res.args_to_skip;
        } else {
            parse_res.is_good = false;
            return parse_res;
        }
        ++i;
    }
    return parse_res;
}

} // namespace CMD