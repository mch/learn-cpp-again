#include <memory>
#include "reporters/DiffReporter.h"
#include "reporters/GenericDiffReporter.h"
#define APPROVALS_GOOGLETEST
#include "ApprovalTests.hpp"

// This puts "received" and "approved" files in approval_tests/ sub-directory,
// keeping the test source directory tidy:
auto directoryDisposer =
    ApprovalTests::Approvals::useApprovalsSubdirectory("approval_tests");

// This doesn't quite work yet because the zed command is not in the devcontainer.
ApprovalTests::DiffInfo zed() {
    return {"zed", "--diff {Received} {Approved}", ApprovalTests::Type::TEXT};
}

auto defaultReporterDisposer = ApprovalTests::Approvals::useAsDefaultReporter(
    std::make_shared<ApprovalTests::GenericDiffReporter>(zed())
);
