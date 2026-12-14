#pragma once

#include "linked_list.hpp"

#include <cstddef>
#include <string>

namespace k03 {

constexpr int kBahayaWeightPercent = 40;
constexpr int kDaurUlangWeightPercent = 35;
constexpr int kVolumeWeightPercent = 25;
static_assert(kBahayaWeightPercent + kDaurUlangWeightPercent +
                      kVolumeWeightPercent ==
                  100,
              "total bobot M2 harus 100%");

struct M2Scores {
    double bahaya = 0.0;
    double daurUlang = 0.0;
    double volume = 0.0;
    double total = 0.0;
};

enum class M2Status {
    OK,
    NOT_VALID,
    MISSING_FIELD,
    INVALID_BAHAYA,
    INVALID_POTENSI,
    INVALID_VOLUME
};

const char* m2StatusToString(M2Status status);

bool scoreTingkatBahaya(int tingkatBahaya, double& score);
double normalizeBenefitScore(double value, double minimum, double maximum);

struct M2Result {
    M2Status status = M2Status::OK;
    M2Scores scores;
};

M2Result calculateM2(const Candidate& candidate, double minimumPotensi,
                     double maximumPotensi, double minimumVolume,
                     double maximumVolume);

struct M2BatchResult {
    std::size_t validCount = 0;
    std::size_t calculatedCount = 0;
    std::size_t failedCount = 0;
    bool rangeAvailable = false;
    double minimumPotensiDaurUlang = 0.0;
    double maximumPotensiDaurUlang = 0.0;
    double minimumVolume = 0.0;
    double maximumVolume = 0.0;
    std::string firstError;
};

M2BatchResult calculateM2ForValidRecords(CandidateList& list);

}  // namespace k03
