#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "m1.hpp"
#include "m2.hpp"
#include "model.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <optional>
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

k03::Candidate makeCandidate(const std::string& id, int bahaya,
                             std::optional<double> potensi,
                             std::optional<double> volume,
                             k03::RecordStatus status =
                                 k03::RecordStatus::VALID) {
    k03::Candidate candidate;
    candidate.id = id;
    candidate.jenisSampah = "ORGANIK";
    candidate.kontaminasiPersen = 0.0;
    candidate.karakteristikMaterial = "MUDAH_TERURAI";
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

void testWeights() {
    expect(k03::kBahayaWeightPercent == 40 &&
               k03::kDaurUlangWeightPercent == 35 &&
               k03::kVolumeWeightPercent == 25 &&
               k03::kBahayaWeightPercent + k03::kDaurUlangWeightPercent +
                       k03::kVolumeWeightPercent ==
                   100,
           "bobot M2 tetap 40/35/25 dan berjumlah 100");
}

void testHazardOrdinal() {
    double score = -1.0;
    for (int level = 0; level <= 4; ++level) {
        expect(k03::scoreTingkatBahaya(level, score) &&
                   score == static_cast<double>(level) * 25.0,
               "bahaya level " + std::to_string(level) + " = " +
                   std::to_string(level * 25));
    }

    score = 123.0;
    expect(!k03::scoreTingkatBahaya(-1, score) && almostEqual(score, 123.0),
           "bahaya level -1 ditolak tanpa skor default");
    expect(!k03::scoreTingkatBahaya(5, score) && almostEqual(score, 123.0),
           "bahaya level 5 ditolak tanpa skor default");
}

void testNormalizeBenefit() {
    expect(almostEqual(k03::normalizeBenefitScore(10.0, 10.0, 110.0), 0.0),
           "BENEFIT nilai minimum = 0");
    expect(almostEqual(k03::normalizeBenefitScore(60.0, 10.0, 110.0), 50.0),
           "BENEFIT nilai tengah = 50");
    expect(almostEqual(k03::normalizeBenefitScore(110.0, 10.0, 110.0), 100.0),
           "BENEFIT nilai maksimum = 100");
    expect(almostEqual(k03::normalizeBenefitScore(40.0, 40.0, 40.0), 50.0),
           "BENEFIT max == min = 50");

    const double unrounded = k03::normalizeBenefitScore(1.0, 0.0, 3.0);
    expect(almostEqual(unrounded, 100.0 / 3.0),
           "BENEFIT menyimpan presisi internal tanpa pembulatan");
}

void testManualM2() {
    const k03::Candidate candidate =
        makeCandidate("MANUAL", 3, 75.0, 60.0);
    const k03::M2Result result =
        k03::calculateM2(candidate, 0.0, 100.0, 10.0, 110.0);
    expect(result.status == k03::M2Status::OK, "M2 manual status OK");
    expect(almostEqual(result.scores.bahaya, 75.0),
           "M2 manual bahaya = 75");
    expect(almostEqual(result.scores.daurUlang, 75.0),
           "M2 manual daur ulang = 75");
    expect(almostEqual(result.scores.volume, 50.0),
           "M2 manual volume = 50");
    expect(almostEqual(result.scores.total, 68.75),
           "M2 manual total = 68.75");
}

void testM2Boundaries() {
    const k03::Candidate low = makeCandidate("BATAS-1", 0, 0.0, 1.0);
    const k03::M2Result lowResult =
        k03::calculateM2(low, 0.0, 100.0, 1.0, 500.0);
    expect(lowResult.status == k03::M2Status::OK &&
               almostEqual(lowResult.scores.total, 0.0),
           "M2 batas bahaya 0/potensi 0/volume 1 = 0.00");

    const k03::Candidate high = makeCandidate("BATAS-2", 4, 100.0, 500.0);
    const k03::M2Result highResult =
        k03::calculateM2(high, 0.0, 100.0, 1.0, 500.0);
    expect(highResult.status == k03::M2Status::OK &&
               almostEqual(highResult.scores.total, 100.0),
           "M2 batas bahaya 4/potensi 100/volume 500 = 100.00");
}

void testM2RejectsInvalidInputs() {
    const k03::Candidate notValid =
        makeCandidate("X1", 2, 50.0, 100.0, k03::RecordStatus::INVALID);
    expect(k03::calculateM2(notValid, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::NOT_VALID,
           "M2 menolak status bukan VALID");

    k03::Candidate missingBahaya = makeCandidate("X2", 2, 50.0, 100.0);
    missingBahaya.tingkatBahaya.reset();
    expect(k03::calculateM2(missingBahaya, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::MISSING_FIELD,
           "M2 menolak tingkat bahaya kosong");

    k03::Candidate missingPotensi =
        makeCandidate("X3", 2, std::nullopt, 100.0);
    expect(k03::calculateM2(missingPotensi, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::MISSING_FIELD,
           "M2 menolak potensi daur ulang kosong");

    k03::Candidate missingVolume =
        makeCandidate("X4", 2, 50.0, std::nullopt);
    expect(k03::calculateM2(missingVolume, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::MISSING_FIELD,
           "M2 menolak volume kosong");

    const k03::Candidate badHazardLow =
        makeCandidate("X5", -1, 50.0, 100.0);
    expect(k03::calculateM2(badHazardLow, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_BAHAYA,
           "M2 menolak bahaya -1");

    const k03::Candidate badHazardHigh =
        makeCandidate("X6", 5, 50.0, 100.0);
    expect(k03::calculateM2(badHazardHigh, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_BAHAYA,
           "M2 menolak bahaya 5");

    const k03::Candidate badPotensiLow =
        makeCandidate("X7", 2, -1.0, 100.0);
    expect(k03::calculateM2(badPotensiLow, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_POTENSI,
           "M2 menolak potensi -1");

    const k03::Candidate badPotensiHigh =
        makeCandidate("X8", 2, 101.0, 100.0);
    expect(k03::calculateM2(badPotensiHigh, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_POTENSI,
           "M2 menolak potensi 101");

    const k03::Candidate badPotensiNan = makeCandidate(
        "X9", 2, std::numeric_limits<double>::quiet_NaN(), 100.0);
    expect(k03::calculateM2(badPotensiNan, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_POTENSI,
           "M2 menolak potensi NaN");

    const k03::Candidate badVolumeLow =
        makeCandidate("X10", 2, 50.0, 0.0);
    expect(k03::calculateM2(badVolumeLow, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_VOLUME,
           "M2 menolak volume 0");

    const k03::Candidate badVolumeHigh =
        makeCandidate("X11", 2, 50.0, 501.0);
    expect(k03::calculateM2(badVolumeHigh, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_VOLUME,
           "M2 menolak volume 501");

    const k03::Candidate badVolumeInf = makeCandidate(
        "X12", 2, 50.0, std::numeric_limits<double>::infinity());
    expect(k03::calculateM2(badVolumeInf, 0.0, 100.0, 1.0, 500.0).status ==
               k03::M2Status::INVALID_VOLUME,
           "M2 menolak volume tak hingga");
}

void testBatchEmpty() {
    k03::CandidateList list;
    const k03::M2BatchResult result = k03::calculateM2ForValidRecords(list);
    expect(result.validCount == 0 && result.calculatedCount == 0 &&
               result.failedCount == 0 && !result.rangeAvailable,
           "batch M2 kosong aman");
}

void testBatchConstantRange() {
    k03::CandidateList list;
    appendCandidate(list, makeCandidate("SAMA-1", 2, 40.0, 50.0));
    appendCandidate(list, makeCandidate("SAMA-2", 2, 40.0, 50.0));

    const k03::M2BatchResult result = k03::calculateM2ForValidRecords(list);
    expect(result.validCount == 2 && result.calculatedCount == 2 &&
               result.failedCount == 0 && result.rangeAvailable,
           "batch M2 dua record terhitung");
    expect(almostEqual(result.minimumPotensiDaurUlang, 40.0) &&
               almostEqual(result.maximumPotensiDaurUlang, 40.0) &&
               almostEqual(result.minimumVolume, 50.0) &&
               almostEqual(result.maximumVolume, 50.0),
           "batch M2 rentang potensi/volume min == max");

    const k03::Node* first = list.findNodeById("SAMA-1");
    expect(first != nullptr && first->data.m2Calculated &&
               almostEqual(first->data.skorBahaya, 50.0) &&
               almostEqual(first->data.skorDaurUlang, 50.0) &&
               almostEqual(first->data.skorVolume, 50.0) &&
               almostEqual(first->data.m2, 50.0),
           "batch M2 max == min memberi semua skor 50 dan M2 50.00");
}

void testBatchMarksUnscoreableRecords() {
    k03::CandidateList list;
    appendCandidate(list, makeCandidate("OK-1", 2, 40.0, 50.0));
    appendCandidate(list, makeCandidate("MISSING-1", 2, 40.0, std::nullopt));
    appendCandidate(list, makeCandidate("INVALID-1", 2, 120.0, 50.0));

    const k03::M2BatchResult result = k03::calculateM2ForValidRecords(list);
    expect(result.validCount == 3 && result.calculatedCount == 1 &&
               result.failedCount == 2,
           "batch M2 menghitung yang valid dan menolak yang tidak bisa diskor");
    expect(!result.firstError.empty(), "batch M2 mencatat kesalahan pertama");

    const k03::Node* valid = list.findNodeById("OK-1");
    expect(valid != nullptr && valid->data.m2Calculated &&
               almostEqual(valid->data.m2, 50.0),
           "batch M2 record valid tetap terhitung");

    const k03::Node* missing = list.findNodeById("MISSING-1");
    expect(missing != nullptr &&
               missing->data.status == k03::RecordStatus::DATA_INCOMPLETE &&
               !missing->data.m2Calculated &&
               missing->data.statusReason.find("M2") != std::string::npos,
           "batch M2 field kosong menjadi DATA_INCOMPLETE tanpa skor");

    const k03::Node* invalid = list.findNodeById("INVALID-1");
    expect(invalid != nullptr &&
               invalid->data.status == k03::RecordStatus::INVALID &&
               !invalid->data.m2Calculated &&
               invalid->data.statusReason.find("M2") != std::string::npos,
           "batch M2 nilai invalid menjadi INVALID tanpa skor");
}

void testDatasetIntegration() {
    k03::CandidateList list;
    k03::LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 30;
    const k03::LoadResult load =
        k03::loadCsv("data/dataset_synthetic.csv", list, options);
    expect(load.ok && load.recordsLoaded == 30,
           "dataset 30 record dimuat untuk M2");
    if (!load.ok) {
        return;
    }

    const k03::M1BatchResult m1 = k03::calculateM1ForValidRecords(list);
    const k03::M2BatchResult result = k03::calculateM2ForValidRecords(list);
    expect(m1.calculatedCount == 30 && result.validCount == 30 &&
               result.calculatedCount == 30 && result.failedCount == 0,
           "batch M2 menghitung 30/30 record dataset");
    expect(result.rangeAvailable &&
               almostEqual(result.minimumPotensiDaurUlang, 0.0) &&
               almostEqual(result.maximumPotensiDaurUlang, 100.0) &&
               almostEqual(result.minimumVolume, 1.0) &&
               almostEqual(result.maximumVolume, 500.0),
           "batch M2 dataset memakai rentang potensi 0..100 dan volume 1..500");

    const k03::Node* first = list.findNodeById("K03-001");
    expect(first != nullptr && first->data.m2Calculated &&
               almostEqual(first->data.skorBahaya, 0.0) &&
               almostEqual(first->data.skorDaurUlang, 95.0) &&
               almostEqual(first->data.skorVolume, 1400.0 / 499.0) &&
               almostEqual(first->data.m2, 33.9514028056112),
           "M2 K03-001 = 33.95");

    const k03::Node* second = list.findNodeById("K03-002");
    expect(second != nullptr && second->data.m2Calculated &&
               almostEqual(second->data.m2, 35.2004008016032),
           "M2 K03-002 = 35.20");

    const k03::Node* third = list.findNodeById("K03-003");
    expect(third != nullptr && third->data.m2Calculated &&
               almostEqual(third->data.m2, 45.0),
           "M2 K03-003 = 45.00");

    const k03::Node* fourth = list.findNodeById("K03-004");
    expect(fourth != nullptr && fourth->data.m2Calculated &&
               almostEqual(fourth->data.m2, 40.0),
           "M2 K03-004 = 40.00");

    expect(first != nullptr && first->data.m1Calculated &&
               almostEqual(first->data.m1, 82.9),
           "batch M2 tidak menghapus hasil M1");

    const k03::M2BatchResult rerun = k03::calculateM2ForValidRecords(list);
    const k03::Node* rerunFirst = list.findNodeById("K03-001");
    expect(rerun.calculatedCount == 30 && rerunFirst != nullptr &&
               rerunFirst->data.m1Calculated &&
               almostEqual(rerunFirst->data.m2, 33.9514028056112),
           "batch M2 dapat dihitung ulang secara stabil");
}

}  // namespace

int main() {
    testWeights();
    testHazardOrdinal();
    testNormalizeBenefit();
    testManualM2();
    testM2Boundaries();
    testM2RejectsInvalidInputs();
    testBatchEmpty();
    testBatchConstantRange();
    testBatchMarksUnscoreableRecords();
    testDatasetIntegration();

    std::cout << "\nM2 checks: " << checks << ", failures: " << failures
              << '\n';
    return failures == 0 ? 0 : 1;
}
