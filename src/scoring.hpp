#pragma once

#include "linked_list.hpp"
#include "m1.hpp"
#include "m2.hpp"

#include <cstddef>
#include <string>

namespace k03 {

constexpr int kM1FinalWeightPercent = 50;
constexpr int kM2FinalWeightPercent = 50;
static_assert(kM1FinalWeightPercent + kM2FinalWeightPercent == 100,
              "total bobot skor akhir harus 100%");

double calculateFinalScore(double m1, double m2);
bool isEligibleForFinalScore(const Candidate& candidate);
bool hasFinalScore(const Candidate& candidate);

struct ScoringBatchResult {
    std::size_t validCount = 0;
    std::size_t finalCalculatedCount = 0;
    std::size_t failedCount = 0;
    M1BatchResult m1;
    M2BatchResult m2;
    std::string firstError;
};

ScoringBatchResult calculateAllScores(CandidateList& list);

}  // namespace k03
