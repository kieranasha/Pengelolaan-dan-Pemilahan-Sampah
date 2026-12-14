#include "m2.hpp"

#include <cmath>
#include <string>

namespace k03 {

namespace {

M2Status validateM2Inputs(const Candidate& candidate) {
    if (candidate.status != RecordStatus::VALID) {
        return M2Status::NOT_VALID;
    }
    if (!candidate.tingkatBahaya.has_value() ||
        !candidate.potensiDaurUlangPersen.has_value() ||
        !candidate.volumeKgPerHari.has_value()) {
        return M2Status::MISSING_FIELD;
    }

    double ignored = 0.0;
    if (!scoreTingkatBahaya(*candidate.tingkatBahaya, ignored)) {
        return M2Status::INVALID_BAHAYA;
    }
    if (!std::isfinite(*candidate.potensiDaurUlangPersen) ||
        *candidate.potensiDaurUlangPersen < 0.0 ||
        *candidate.potensiDaurUlangPersen > 100.0) {
        return M2Status::INVALID_POTENSI;
    }
    if (!std::isfinite(*candidate.volumeKgPerHari) ||
        *candidate.volumeKgPerHari < 1.0 ||
        *candidate.volumeKgPerHari > 500.0) {
        return M2Status::INVALID_VOLUME;
    }
    return M2Status::OK;
}

void resetM2(Candidate& candidate) {
    candidate.skorBahaya = 0.0;
    candidate.skorDaurUlang = 0.0;
    candidate.skorVolume = 0.0;
    candidate.m2 = 0.0;
    candidate.m2Calculated = false;
    candidate.scored = false;
}

}  // namespace

const char* m2StatusToString(M2Status status) {
    switch (status) {
        case M2Status::OK:
            return "ok";
        case M2Status::NOT_VALID:
            return "record bukan VALID";
        case M2Status::MISSING_FIELD:
            return "field M2 tidak lengkap";
        case M2Status::INVALID_BAHAYA:
            return "tingkat_bahaya di luar 0..4";
        case M2Status::INVALID_POTENSI:
            return "potensi_daur_ulang_persen di luar 0..100";
        case M2Status::INVALID_VOLUME:
            return "volume_kg_per_hari di luar 1..500";
    }
    return "status M2 tidak dikenal";
}

bool scoreTingkatBahaya(int tingkatBahaya, double& score) {
    if (tingkatBahaya < 0 || tingkatBahaya > 4) {
        return false;
    }
    score = static_cast<double>(tingkatBahaya) * 25.0;
    return true;
}

double normalizeBenefitScore(double value, double minimum, double maximum) {
    if (maximum == minimum) {
        return 50.0;
    }
    return 100.0 * (value - minimum) / (maximum - minimum);
}

M2Result calculateM2(const Candidate& candidate, double minimumPotensi,
                     double maximumPotensi, double minimumVolume,
                     double maximumVolume) {
    M2Result result;
    result.status = validateM2Inputs(candidate);
    if (result.status != M2Status::OK) {
        return result;
    }

    scoreTingkatBahaya(*candidate.tingkatBahaya, result.scores.bahaya);
    result.scores.daurUlang =
        normalizeBenefitScore(*candidate.potensiDaurUlangPersen,
                              minimumPotensi, maximumPotensi);
    result.scores.volume = normalizeBenefitScore(*candidate.volumeKgPerHari,
                                                 minimumVolume, maximumVolume);
    result.scores.total =
        (static_cast<double>(kBahayaWeightPercent) / 100.0) *
            result.scores.bahaya +
        (static_cast<double>(kDaurUlangWeightPercent) / 100.0) *
            result.scores.daurUlang +
        (static_cast<double>(kVolumeWeightPercent) / 100.0) *
            result.scores.volume;
    return result;
}

M2BatchResult calculateM2ForValidRecords(CandidateList& list) {
    M2BatchResult result;

    Node* current = list.head();
    while (current != nullptr) {
        resetM2(current->data);
        current = current->next;
    }

    bool hasRange = false;
    current = list.head();
    while (current != nullptr) {
        if (current->data.status == RecordStatus::VALID) {
            ++result.validCount;
            if (validateM2Inputs(current->data) == M2Status::OK) {
                const double potensi =
                    *current->data.potensiDaurUlangPersen;
                const double volume = *current->data.volumeKgPerHari;
                if (!hasRange) {
                    result.minimumPotensiDaurUlang = potensi;
                    result.maximumPotensiDaurUlang = potensi;
                    result.minimumVolume = volume;
                    result.maximumVolume = volume;
                    hasRange = true;
                } else {
                    if (potensi < result.minimumPotensiDaurUlang) {
                        result.minimumPotensiDaurUlang = potensi;
                    }
                    if (potensi > result.maximumPotensiDaurUlang) {
                        result.maximumPotensiDaurUlang = potensi;
                    }
                    if (volume < result.minimumVolume) {
                        result.minimumVolume = volume;
                    }
                    if (volume > result.maximumVolume) {
                        result.maximumVolume = volume;
                    }
                }
            }
        }
        current = current->next;
    }
    result.rangeAvailable = hasRange;

    current = list.head();
    while (current != nullptr) {
        if (current->data.status == RecordStatus::VALID) {
            const M2Result m2 =
                calculateM2(current->data, result.minimumPotensiDaurUlang,
                            result.maximumPotensiDaurUlang,
                            result.minimumVolume, result.maximumVolume);
            if (m2.status == M2Status::OK) {
                current->data.skorBahaya = m2.scores.bahaya;
                current->data.skorDaurUlang = m2.scores.daurUlang;
                current->data.skorVolume = m2.scores.volume;
                current->data.m2 = m2.scores.total;
                current->data.m2Calculated = true;
                ++result.calculatedCount;
            } else {
                ++result.failedCount;
                const std::string reason =
                    std::string("M2: ") + m2StatusToString(m2.status);
                if (m2.status == M2Status::MISSING_FIELD) {
                    current->data.status = RecordStatus::DATA_INCOMPLETE;
                } else {
                    current->data.status = RecordStatus::INVALID;
                }
                current->data.statusReason = reason;
                if (result.firstError.empty()) {
                    result.firstError = current->data.id + ": " + reason;
                }
            }
        }
        current = current->next;
    }

    return result;
}

}  // namespace k03
