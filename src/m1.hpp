#pragma once

#include "linked_list.hpp"

#include <cstddef>
#include <string>

namespace k03 {

constexpr int kJenisWeightPercent = 50;
constexpr int kKontaminasiWeightPercent = 30;
constexpr int kKarakteristikWeightPercent = 20;
static_assert(kJenisWeightPercent + kKontaminasiWeightPercent +
                      kKarakteristikWeightPercent ==
                  100,
              "total bobot M1 harus 100%");

struct M1Scores {
    double jenis = 0.0;
    double kontaminasi = 0.0;
    double karakteristik = 0.0;
    double total = 0.0;
};

enum class M1Status {
    OK,
    NOT_VALID,
    MISSING_FIELD,
    UNKNOWN_JENIS,
    UNKNOWN_KARAKTERISTIK
};

const char* m1StatusToString(M1Status status);

bool scoreJenisSampah(const std::string& jenisSampah, double& score);
bool scoreKarakteristikMaterial(const std::string& karakteristikMaterial,
                                double& score);
double normalizeCostScore(double value, double minimum, double maximum);

struct M1Result {
    M1Status status = M1Status::OK;
    M1Scores scores;
};

M1Result calculateM1(const Candidate& candidate, double minimumKontaminasi,
                     double maximumKontaminasi);

struct M1BatchResult {
    std::size_t validCount = 0;
    std::size_t calculatedCount = 0;
    std::size_t failedCount = 0;
    bool rangeAvailable = false;
    double minimumKontaminasi = 0.0;
    double maximumKontaminasi = 0.0;
    std::string firstError;
};

M1BatchResult calculateM1ForValidRecords(CandidateList& list);

}  // namespace k03
