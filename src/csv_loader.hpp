#pragma once

#include "linked_list.hpp"

#include <cstddef>
#include <string>

namespace k03 {

struct LoadOptions {
    bool requireAllValid = true;
    std::size_t expectedCount = 0;
};

struct LoadResult {
    bool ok = false;
    std::size_t recordsLoaded = 0;
    std::size_t errorLine = 0;
    std::string error;
};

struct SaveResult {
    bool ok = false;
    std::size_t recordsWritten = 0;
    std::string error;
};

LoadResult loadCsv(const std::string& path, CandidateList& target,
                   const LoadOptions& options = LoadOptions{});
SaveResult saveCsv(const std::string& path, const CandidateList& source);

}  // namespace k03
