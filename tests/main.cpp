#include <memory>
#include <fmt/ranges.h>
#define APPROVAL_TESTS_DEFAULT_STREAM_CONVERTER FmtToString
#include "reporters/DiffReporter.h"
#include "reporters/GenericDiffReporter.h"
#define APPROVALS_GOOGLETEST
#include "ApprovalTests.hpp"

// This puts "received" and "approved" files in approval_tests/ sub-directory,
// keeping the test source directory tidy:
auto directoryDisposer =
    ApprovalTests::Approvals::useApprovalsSubdirectory("approval_tests");

ApprovalTests::DiffInfo console() {
    return {"diff", "{Received} {Approved}", ApprovalTests::Type::TEXT};
}

auto defaultReporterDisposer = ApprovalTests::Approvals::useAsDefaultReporter(
    std::make_shared<ApprovalTests::GenericDiffReporter>(console())
);
