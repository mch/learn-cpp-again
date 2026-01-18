#include <vector>
#include "gtest/gtest.h"
#include "ApprovalTests.hpp"

#include "string_utils.h"

TEST(StringUtils, trim_removes_leading_and_trailing_whitespace)
{
    // TODO What characters count as whitespace?
    // - space
    // - tab
    // - newline?
    // - non-breaking space??
    // - other code points?
    const std::vector<std::string> test_strings = {
        "no trim",
        "  left trim",
        "right trim  ",
        "",
        "  ",
        "  both trim  ",
        // "\t\tboth trim tabs\t\t"
    };
    std::vector<std::string> result = {};
    result.reserve(test_strings.size());
    for (const auto & input : test_strings) {
         result.push_back(StringUtils::trim(input));
    }
    ApprovalTests::Approvals::verifyAll(result);
}
