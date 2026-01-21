#include <vector>
#include "gtest/gtest.h"
#include <fmt/ranges.h>
#define APPROVAL_TESTS_DEFAULT_STREAM_CONVERTER FmtToString

#include "ApprovalTests.hpp"

#include "string_utils.h"

TEST(StringUtils, TrimRemovesLeadingAndTrailingWhitespace)
{
    // Per https://en.cppreference.com/w/cpp/string/wide/iswspace, whitespace
    // is locale dependant, and ISO 30112 defines POSIX space characters as
    // Unicode characters U+0009..U+000D, U+0020, U+1680, U+180E, U+2000..U+2006,
    // U+2008..U+200A, U+2028, U+2029, U+205F, and U+3000.
    const std::vector<std::string> kTestStrings = {
        "no trim",
        "  left trim",
        "right trim  ",
        "",
        "  ",
        "  both trim  ",
        "\t\tboth trim tabs\t\t"
    };
    std::vector<std::string> result = {};
    result.reserve(kTestStrings.size());
    for (const auto & input : kTestStrings) {
         result.push_back(StringUtils::trim(input));
    }
    ApprovalTests::Approvals::verifyAll(result);
    }

TEST(StringUtils, Split) {
    const std::vector<std::string> testString = {
        "",
        "no delims",
        " a delim,ok"
    };
    std::vector<std::vector<std::string>> result = {};
    result.reserve(testString.size());
    for (const auto& input : testString) {
        result.push_back(StringUtils::split(input, ','));
    }
    ApprovalTests::Approvals::verifyAll(result);
}

TEST(StringUtils, Join) {
    const std::vector<std::vector<std::string>> testParts = {
        {},
        {"hello"},
        {"hello", "world"}
    };
    std::vector<std::string> result = {};
    result.reserve(testParts.size());
    for (const auto& input : testParts) {
        result.push_back(StringUtils::join(input, " "));
    }
    ApprovalTests::Approvals::verifyAll(result);
}
