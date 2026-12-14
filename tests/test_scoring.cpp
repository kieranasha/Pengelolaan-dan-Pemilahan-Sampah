#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "m1.hpp"
#include "m2.hpp"
#include "model.hpp"
#include "ranking.hpp"
#include "scoring.hpp"

#include <cmath>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

namespace {

int checks = 0;
int failures = 0;

void expect(bool condition, const std::string& name) {
    ++checks;
    if (condition) {
        std::cout << "PASS " << name << '\n';
    } else {
        ++failures;
        std::cout << "FAIL " << name << '\n';
    }
}

bool almostEqual(double actual, double expected, double tolerance = 1e-9) {
    return std::fabs(actual - expected) <= tolerance;
}

k03::Candidate makeCandidate(const std::string& id, const std::string& jenis,
                             std::optional<double> kontaminasi,
                             const std::string& karakteristik, int bahaya,
                             std::optional<double> potensi,
                             std::optional<double> volume,
                             k03::RecordStatus status =
                                 k03::RecordStatus::VALID) {
    k03::Candidate candidate;
    candidate.id = id;
    candidate.jenisSampah = jenis;
    candidate.kontaminasiPersen = kontaminasi;
    candidate.karakteristikMaterial = karakteristik;
    candidate.tingkatBahaya = bahaya;
    candidate.potensiDaurUlangPersen = potensi;
    candidate.volumeKgPerHari = volume;
    candidate.status = status;
    return candidate;
}

void appendCandidate(k03::CandidateList& list, const k03::Candidate& candidate) {
    std::string error;
    expect(list.append(candidate, error), "append " + candidate.id);
}

void testWeightsAndFormula() {
    expect(k03::kM1FinalWeightPercent == 50 &&
               k03::kM2FinalWeightPercent == 50 &&
               k03::kM1FinalWeightPercent + k03::kM2FinalWeightPercent == 100,
           "bobot skor akhir 50/50 dan berjumlah 100");
    expect(almostEqual(k03::calculateFinalScore(82.9, 33.9514028056112),
                       58.4257014028056),
           "S K03-001 sesuai 0.50*M1 + 0.50*M2");
    expect(almostEqual(k03::calculateFinalScore(100.0, 0.0), 50.0),
           "S bukan penjumlahan mentah M1+M2");
    expect(almostEqual(k03::calculateFinalScore(0.0, 100.0), 50.0),
           "S simetris untuk bobot 50/50");
}

void testEligibility() {
    k03::Candidate candidate;
    candidate.status = k03::RecordStatus::VALID;
    candidate.m1Calculated = true;
    candidate.m2Calculated = true;

    expect(k03::isEligibleForFinalScore(candidate),
           "VALID + M1 + M2 layak mendapat S");
    expect(!k03::hasFinalScore(candidate),
           "layak belum berarti S sudah disimpan");

    candidate.scored = true;
    expect(k03::hasFinalScore(candidate), "VALID + scored masuk ranking");

    candidate.status = k03::RecordStatus::DATA_INCOMPLETE;
    expect(!k03::isEligibleForFinalScore(candidate) &&
               !k03::hasFinalScore(candidate),
           "status non-VALID tidak layak dan tidak masuk ranking");
}

void testEmpty() {
    k03::CandidateList list;
    const k03::ScoringBatchResult result = k03::calculateAllScores(list);
    expect(result.validCount == 0 && result.finalCalculatedCount == 0 &&
               result.failedCount == 0,
           "list kosong: skor akhir aman");

    std::ostringstream out;
    k03::showRanking(list, out, false);
    expect(out.str().find("Tidak ada record VALID") != std::string::npos,
           "list kosong: ranking kosong");
}

void testConstantRange() {
    k03::CandidateList list;
    appendCandidate(list,
                    makeCandidate("ONE", "ORGANIK", 50.0, "MUDAH_TERURAI", 2,
                                  50.0, 10.0));

    const k03::ScoringBatchResult result = k03::calculateAllScores(list);
    const k03::Node* node = list.findNodeById("ONE");
    expect(result.validCount == 1 && result.finalCalculatedCount == 1 &&
               result.failedCount == 0,
           "satu record: S dihitung 1/1");
    expect(node != nullptr && node->data.scored &&
               almostEqual(node->data.m1, 85.0) &&
               almostEqual(node->data.m2, 50.0) &&
               almostEqual(node->data.skorAkhir, 67.5),
           "satu record: max == min memberi M1=85, M2=50, S=67.5");
}

void testDatasetIntegration() {
    k03::CandidateList list;
    k03::LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 30;
    const k03::LoadResult load =
        k03::loadCsv("data/dataset_synthetic.csv", list, options);
    expect(load.ok && load.recordsLoaded == 30,
           "dataset 30 record dimuat untuk skor akhir");
    if (!load.ok) {
        return;
    }

    const k03::ScoringBatchResult result = k03::calculateAllScores(list);
    expect(result.validCount == 30 && result.finalCalculatedCount == 30 &&
               result.failedCount == 0,
           "skor akhir dataset 30/30 VALID");
    expect(result.m1.calculatedCount == 30 &&
               result.m2.calculatedCount == 30,
           "M1 dan M2 masing-masing 30/30 sebelum S");

    const k03::Node* first = list.findNodeById("K03-001");
    const k03::Node* second = list.findNodeById("K03-002");
    const k03::Node* third = list.findNodeById("K03-003");
    const k03::Node* fourth = list.findNodeById("K03-004");
    expect(first != nullptr && first->data.scored &&
               almostEqual(first->data.skorAkhir, 58.4257014028056),
           "S K03-001 = 58.43");
    expect(second != nullptr && second->data.scored &&
               almostEqual(second->data.skorAkhir, 67.6002004008016),
           "S K03-002 = 67.60");
    expect(third != nullptr && third->data.scored &&
               almostEqual(third->data.skorAkhir, 31.75),
           "S K03-003 = 31.75");
    expect(fourth != nullptr && fourth->data.scored &&
               almostEqual(fourth->data.skorAkhir, 24.5),
           "S K03-004 = 24.50");

    std::ostringstream rankingOut;
    k03::showRanking(list, rankingOut, false);
    const std::string text = rankingOut.str();
    expect(text.find("Ranking final (S = 0.50*M1 + 0.50*M2; 30 record VALID)") !=
               std::string::npos,
           "ranking final dataset berisi 30 record VALID");
    expect(text.find("30. ") != std::string::npos,
           "ranking final menampilkan urutan ke-30");
    expect(text.find("Record tidak masuk ranking") == std::string::npos,
           "dataset all-VALID tidak punya record eksklusi");

    const k03::ScoringBatchResult rerun = k03::calculateAllScores(list);
    const k03::Node* rerunFirst = list.findNodeById("K03-001");
    expect(rerun.finalCalculatedCount == 30 && rerunFirst != nullptr &&
               rerunFirst->data.scored &&
               almostEqual(rerunFirst->data.skorAkhir, 58.4257014028056),
           "skor akhir dapat dihitung ulang secara stabil");
}

void testOnlyValidScored() {
    k03::CandidateList list;
    appendCandidate(list,
                    makeCandidate("K03-101", "ORGANIK", 10.0, "MUDAH_TERURAI",
                                  1, 20.0, 10.0));
    appendCandidate(list,
                    makeCandidate("K03-102", "ANORGANIK_DAUR_ULANG", 30.0,
                                  "DAPAT_DIDAUR_ULANG", 3, 80.0, 100.0));
    appendCandidate(list,
                    makeCandidate("K03-103", "ORGANIK", std::nullopt,
                                  "MUDAH_TERURAI", 1, 20.0, 10.0));
    appendCandidate(list,
                    makeCandidate("K03-104", "ORGANIK", 20.0, "MUDAH_TERURAI",
                                  1, 20.0, 10.0,
                                  k03::RecordStatus::INVALID));
    appendCandidate(list,
                    makeCandidate("K03-105", "ORGANIK", 20.0, "MUDAH_TERURAI",
                                  1, 20.0, 10.0,
                                  k03::RecordStatus::DATA_INCOMPLETE));
    appendCandidate(list,
                    makeCandidate("K03-106", "ORGANIK", 20.0, "MUDAH_TERURAI",
                                  -1, 20.0, 10.0));

    const k03::ScoringBatchResult result = k03::calculateAllScores(list);
    expect(result.validCount == 4 && result.finalCalculatedCount == 2 &&
               result.failedCount == 2,
           "hanya record VALID lengkap yang mendapat S");

    const k03::Node* validA = list.findNodeById("K03-101");
    const k03::Node* validB = list.findNodeById("K03-102");
    const k03::Node* missingM1 = list.findNodeById("K03-103");
    const k03::Node* invalid = list.findNodeById("K03-104");
    const k03::Node* incomplete = list.findNodeById("K03-105");
    const k03::Node* badM2 = list.findNodeById("K03-106");

    expect(validA != nullptr && validA->data.scored &&
               validB != nullptr && validB->data.scored,
           "dua record VALID lengkap mendapat skor akhir");
    expect(missingM1 != nullptr &&
               missingM1->data.status == k03::RecordStatus::DATA_INCOMPLETE &&
               !missingM1->data.scored &&
               missingM1->data.statusReason.find("M1") != std::string::npos,
           "kontaminasi kosong: DATA_INCOMPLETE tanpa S");
    expect(invalid != nullptr &&
               invalid->data.status == k03::RecordStatus::INVALID &&
               !invalid->data.scored,
           "record INVALID tetap tanpa S");
    expect(incomplete != nullptr &&
               incomplete->data.status ==
                   k03::RecordStatus::DATA_INCOMPLETE &&
               !incomplete->data.scored,
           "record DATA_INCOMPLETE tetap tanpa S");
    expect(badM2 != nullptr &&
               badM2->data.status == k03::RecordStatus::INVALID &&
               !badM2->data.scored &&
               badM2->data.statusReason.find("M2") != std::string::npos,
           "bahaya di luar rentang ditolak M2 tanpa S");

    std::ostringstream out;
    k03::showRanking(list, out, false);
    const std::string text = out.str();
    expect(text.find("K03-103: DATA_INCOMPLETE - M1: field M1 tidak lengkap "
                     "(tidak masuk ranking)") != std::string::npos,
           "ranking menampilkan alasan DATA_INCOMPLETE");
    expect(text.find("K03-106: INVALID - M2: tingkat_bahaya di luar 0..4 "
                     "(tidak masuk ranking)") != std::string::npos,
           "ranking menampilkan alasan INVALID");
}

void testUnscoredValidExcluded() {
    k03::CandidateList list;
    appendCandidate(list,
                    makeCandidate("K03-201", "ORGANIK", 10.0, "MUDAH_TERURAI",
                                  1, 20.0, 10.0));

    std::ostringstream out;
    k03::showRanking(list, out, false);
    const std::string text = out.str();
    expect(text.find("Tidak ada record VALID dengan skor akhir") !=
               std::string::npos,
           "VALID belum diskor tidak ditampilkan sebagai ranking");
    expect(text.find("K03-201: VALID - skor akhir belum tersedia "
                     "(tidak masuk ranking)") != std::string::npos,
           "ranking menjelaskan skor akhir belum tersedia");
}

}  // namespace

int main() {
    testWeightsAndFormula();
    testEligibility();
    testEmpty();
    testConstantRange();
    testDatasetIntegration();
    testOnlyValidScored();
    testUnscoredValidExcluded();

    std::cout << "\nScoring checks: " << checks << ", failures: " << failures
              << '\n';
    return failures == 0 ? 0 : 1;
}
