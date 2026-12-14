#include "scoring.hpp"

#include <string>

namespace k03 {

double calculateFinalScore(double m1, double m2) {
    return (static_cast<double>(kM1FinalWeightPercent) / 100.0) * m1 +
           (static_cast<double>(kM2FinalWeightPercent) / 100.0) * m2;
}

bool isEligibleForFinalScore(const Candidate& candidate) {
    return candidate.status == RecordStatus::VALID &&
           candidate.m1Calculated && candidate.m2Calculated;
}

bool hasFinalScore(const Candidate& candidate) {
    return candidate.status == RecordStatus::VALID && candidate.scored;
}

ScoringBatchResult calculateAllScores(CandidateList& list) {
    ScoringBatchResult result;

    Node* current = list.head();
    while (current != nullptr) {
        current->data.skorAkhir = 0.0;
        current->data.scored = false;
        if (current->data.status == RecordStatus::VALID) {
            ++result.validCount;
        }
        current = current->next;
    }

    result.m1 = calculateM1ForValidRecords(list);
    result.m2 = calculateM2ForValidRecords(list);

    current = list.head();
    while (current != nullptr) {
        if (current->data.status == RecordStatus::VALID) {
            if (isEligibleForFinalScore(current->data)) {
                current->data.skorAkhir =
                    calculateFinalScore(current->data.m1,
                                        current->data.m2);
                current->data.scored = true;
                ++result.finalCalculatedCount;
            } else {
                current->data.status = RecordStatus::DATA_INCOMPLETE;
                if (current->data.statusReason.empty()) {
                    current->data.statusReason =
                        "S: komponen M1/M2 belum lengkap";
                }
                if (result.firstError.empty()) {
                    result.firstError =
                        current->data.id + ": " +
                        current->data.statusReason;
                }
            }
        }
        current = current->next;
    }

    result.failedCount =
        result.validCount - result.finalCalculatedCount;
    if (result.firstError.empty()) {
        if (!result.m1.firstError.empty()) {
            result.firstError = result.m1.firstError;
        } else {
            result.firstError = result.m2.firstError;
        }
    }
    return result;
}

}  // namespace k03
