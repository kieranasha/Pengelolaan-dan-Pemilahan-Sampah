#pragma once

#include "linked_list.hpp"

#include <iosfwd>
#include <string>

namespace k03 {

bool priorityComesBefore(const Candidate& left, const Candidate& right);
void selectionSortByPriority(CandidateList& list,
                             std::ostream* traceOut = nullptr,
                             int traceDepth = 0);

Node* linearSearchById(CandidateList& list, const std::string& id);
const Node* linearSearchById(const CandidateList& list, const std::string& id);
Node* linearSearchByJenis(CandidateList& list, const std::string& jenisSampah);
const Node* linearSearchByJenis(const CandidateList& list,
                                const std::string& jenisSampah);

}  // namespace k03
