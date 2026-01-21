#pragma once

#include <string>
#include <vector>

class StringUtils {
   public:
    static std::string trim(const std::string& input);
    static std::vector<std::string> split(const std::string& input, char delim);
    static std::string join(const std::vector<std::string>& parts, const std::string& separator);
};
