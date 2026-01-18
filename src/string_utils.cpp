#include "string_utils.h"

#include <string>

std::string StringUtils::trim(const std::string &input) {
    std::string result;
    bool non_space_encountered = false;
    for (std::string::const_iterator iter = input.begin(); iter != input.end(); ++iter) {
        if (non_space_encountered) {
            result.push_back(*iter);
        } else if (*iter != ' ') {
            result.push_back(*iter);
            non_space_encountered = true;
        }
    }

    const size_t ugh = result.find_last_not_of(" ");
    if (ugh != std::string::npos) {
        result = result.substr(0, ugh + 1);
    }
    return result;
}
