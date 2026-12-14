#include "m1.hpp"

#include <string>

namespace k03 {

namespace {

M1Status validateM1Inputs(const Candidate& candidate) {
    if (candidate.status != RecordStatus::VALID) {
        return M1Status::NOT_VALID;
    }
    if (!candidate.kontaminasiPersen.has_value() ||
        candidate.jenisSampah.empty() ||
        candidate.karakteristikMaterial.empty()) {
        return M1Status::MISSING_FIELD;
    }

    double ignored = 0.0;
    if (!scoreJenisSampah(candidate.jenisSampah, ignored)) {
        return M1Status::UNKNOWN_JENIS;
    }
    if (!scoreKarakteristikMaterial(candidate.karakteristikMaterial, ignored)) {
        return M1Status::UNKNOWN_KARAKTERISTIK;
    }
    return M1Status::OK;
}

void resetM1(Candidate& candidate) {
    candidate.skorJenis = 0.0;
    candidate.skorKontaminasi = 0.0;
    candidate.skorKarakteristik = 0.0;
    candidate.m1 = 0.0;
    candidate.m1Calculated = false;
    candidate.scored = false;
}

}  // namespace

const char* m1StatusToString(M1Status status) {
    switch (status) {
        case M1Status::OK:
            return "ok";
        case M1Status::NOT_VALID:
            return "record bukan VALID";
        case M1Status::MISSING_FIELD:
            return "field M1 tidak lengkap";
        case M1Status::UNKNOWN_JENIS:
            return "jenis_sampah tidak dikenal";
        case M1Status::UNKNOWN_KARAKTERISTIK:
            return "karakteristik_material tidak dikenal";
    }
    return "status M1 tidak dikenal";
}

bool scoreJenisSampah(const std::string& jenisSampah, double& score) {
    if (jenisSampah == "ORGANIK") {
        score = 100.0;
    } else if (jenisSampah == "ANORGANIK_DAUR_ULANG") {
        score = 75.0;
    } else if (jenisSampah == "RESIDU") {
        score = 25.0;
    } else if (jenisSampah == "B3") {
        score = 0.0;
    } else {
        return false;
    }
    return true;
}

bool scoreKarakteristikMaterial(const std::string& karakteristikMaterial,
                                double& score) {
    if (karakteristikMaterial == "MUDAH_TERURAI") {
        score = 100.0;
    } else if (karakteristikMaterial == "DAPAT_DIDAUR_ULANG") {
        score = 80.0;
    } else if (karakteristikMaterial == "RESIDU") {
        score = 30.0;
    } else if (karakteristikMaterial == "BERBAHAYA") {
        score = 0.0;
    } else {
        return false;
    }
    return true;
}

double normalizeCostScore(double value, double minimum, double maximum) {
    if (maximum == minimum) {
        return 50.0;
    }
    return 100.0 * (maximum - value) / (maximum - minimum);
}

M1Result calculateM1(const Candidate& candidate, double minimumKontaminasi,
                     double maximumKontaminasi) {
    M1Result result;
    result.status = validateM1Inputs(candidate);
    if (result.status != M1Status::OK) {
        return result;
    }

    scoreJenisSampah(candidate.jenisSampah, result.scores.jenis);
    result.scores.kontaminasi =
        normalizeCostScore(*candidate.kontaminasiPersen, minimumKontaminasi,
                           maximumKontaminasi);
    scoreKarakteristikMaterial(candidate.karakteristikMaterial,
                               result.scores.karakteristik);
    result.scores.total =
        (static_cast<double>(kJenisWeightPercent) / 100.0) *
            result.scores.jenis +
        (static_cast<double>(kKontaminasiWeightPercent) / 100.0) *
            result.scores.kontaminasi +
        (static_cast<double>(kKarakteristikWeightPercent) / 100.0) *
            result.scores.karakteristik;
    return result;
}

M1BatchResult calculateM1ForValidRecords(CandidateList& list) {
    M1BatchResult result;

    Node* current = list.head();
    while (current != nullptr) {
        resetM1(current->data);
        current = current->next;
    }

    bool hasRange = false;
    current = list.head();
    while (current != nullptr) {
        if (current->data.status == RecordStatus::VALID) {
            ++result.validCount;
            if (validateM1Inputs(current->data) == M1Status::OK) {
                const double value = *current->data.kontaminasiPersen;
                if (!hasRange) {
                    result.minimumKontaminasi = value;
                    result.maximumKontaminasi = value;
                    hasRange = true;
                } else {
                    if (value < result.minimumKontaminasi) {
                        result.minimumKontaminasi = value;
                    }
                    if (value > result.maximumKontaminasi) {
                        result.maximumKontaminasi = value;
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
            const M1Result m1 =
                calculateM1(current->data, result.minimumKontaminasi,
                            result.maximumKontaminasi);
            if (m1.status == M1Status::OK) {
                current->data.skorJenis = m1.scores.jenis;
                current->data.skorKontaminasi = m1.scores.kontaminasi;
                current->data.skorKarakteristik = m1.scores.karakteristik;
                current->data.m1 = m1.scores.total;
                current->data.m1Calculated = true;
                ++result.calculatedCount;
            } else {
                ++result.failedCount;
                const std::string reason =
                    std::string("M1: ") + m1StatusToString(m1.status);
                if (m1.status == M1Status::MISSING_FIELD) {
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
