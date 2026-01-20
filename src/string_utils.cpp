#include "string_utils.h"

#include <string>
#include <vector>

std::string StringUtils::trim(const std::string& input) {
    std::string result;
    const size_t first_non_space = input.find_first_not_of(" \t");
    const size_t last_non_space = input.find_last_not_of(" \t");
    if (first_non_space != std::string::npos && last_non_space != std::string::npos) {
        result = input.substr(first_non_space, last_non_space - first_non_space + 1);
    }
    return result;
}

std::vector<std::string> StringUtils::split(const std::string& input, char delim) {
    return {input};
}
