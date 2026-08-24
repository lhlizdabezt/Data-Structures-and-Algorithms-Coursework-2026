#pragma once

#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace parking::evidence {

struct DemoExportRequest {
    std::filesystem::path dataDirectory;
    std::filesystem::path outputFile;
    std::optional<std::filesystem::path> unitTestEvidenceFile;
    std::optional<std::filesystem::path> sanitizerEvidenceFile;
};

struct DemoExportResult {
    std::filesystem::path outputFile;
    std::size_t eventCount{0};
    std::vector<std::string> finalInvariantErrors;
    bool unitTestEvidenceAccepted{false};
    bool sanitizerEvidenceAccepted{false};
};

// Run the defense scenario through ParkingSystem and write an immutable JSON record.
// This function accepts no business callback and cannot replace a core algorithm.
[[nodiscard]] DemoExportResult exportCanonicalDemo(const DemoExportRequest& request);

}  // namespace parking::evidence
