#pragma once

#include "linked_list.hpp"

#include <cstddef>
#include <iosfwd>

namespace k03 {

std::size_t buildRanking(CandidateList& list, std::ostream& out, bool trace,
                         int traceDepth = 0);
void showRanking(CandidateList& list, std::ostream& out, bool trace,
                 int traceDepth = 0);

}  // namespace k03
