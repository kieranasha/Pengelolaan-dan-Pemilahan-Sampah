#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "m1.hpp"
#include "model.hpp"

#include <cmath>
#include <iostream>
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

k03::Candidate makeCandidate(const std::string& id, const std::string& jenis,
                             std::optional<double> kontaminasi,
                             const std::string& karakteristik,
                             k03::RecordStatus status =
                                 k03::RecordStatus::VALID) {
    k03::Candidate candidate;
    candidate.id = id;
    candidate.jenisSampah = jenis;
    candidate.kontaminasiPersen = kontaminasi;
    candidate.karakteristikMaterial = karakteristik;
    candidate.tingkatBahaya = 0;
    candidate.potensiDaurUlangPersen = 50.0;
    candidate.volumeKgPerHari = 10.0;
    candidate.status = status;
    return candidate;
}

void appendCandidate(k03::CandidateList& list, const k03::Candidate& candidate) {
    std::string error;
    expect(list.append(candidate, error), "append " + candidate.id);
}

void testJenisMapping() {
    double score = -1.0;
    expect(k03::scoreJenisSampah("ORGANIK", score) && score == 100.0,
           "jenis ORGANIK = 100");
    expect(k03::scoreJenisSampah("ANORGANIK_DAUR_ULANG", score) &&
               score == 75.0,
           "jenis ANORGANIK_DAUR_ULANG = 75");
    expect(k03::scoreJenisSampah("RESIDU", score) && score == 25.0,
           "jenis RESIDU = 25");
    expect(k03::scoreJenisSampah("B3", score) && score == 0.0,
           "jenis B3 = 0");

    score = 123.0;
    expect(!k03::scoreJenisSampah("TIDAK_DIKENAL", score) &&
               almostEqual(score, 123.0),
           "jenis tak dikenal ditolak tanpa skor default");
}

void testKarakteristikMapping() {
    double score = -1.0;
    expect(k03::scoreKarakteristikMaterial("MUDAH_TERURAI", score) &&
               score == 100.0,
           "karakteristik MUDAH_TERURAI = 100");
    expect(k03::scoreKarakteristikMaterial("DAPAT_DIDAUR_ULANG", score) &&
               score == 80.0,
           "karakteristik DAPAT_DIDAUR_ULANG = 80");
    expect(k03::scoreKarakteristikMaterial("RESIDU", score) && score == 30.0,
           "karakteristik RESIDU = 30");
    expect(k03::scoreKarakteristikMaterial("BERBAHAYA", score) &&
               score == 0.0,
           "karakteristik BERBAHAYA = 0");

    score = 123.0;
    expect(!k03::scoreKarakteristikMaterial("SULIT_TERURAI", score) &&
               almostEqual(score, 123.0),
           "karakteristik SULIT_TERURAI ditolak tanpa skor default");
    expect(!k03::scoreKarakteristikMaterial("TIDAK_DIKENAL", score) &&
               almostEqual(score, 123.0),
           "karakteristik tak dikenal ditolak tanpa skor default");
}

void testNormalizeCost() {
    expect(almostEqual(k03::normalizeCostScore(0.0, 0.0, 100.0), 100.0),
           "COST kontaminasi minimum = 100");
    expect(almostEqual(k03::normalizeCostScore(100.0, 0.0, 100.0), 0.0),
           "COST kontaminasi maksimum = 0");
    expect(almostEqual(k03::normalizeCostScore(50.0, 0.0, 100.0), 50.0),
           "COST kontaminasi tengah = 50");
    expect(almostEqual(k03::normalizeCostScore(25.0, 0.0, 100.0), 75.0),
           "COST kontaminasi 25 dari 0..100 = 75");
    expect(almostEqual(k03::normalizeCostScore(25.0, 25.0, 25.0), 50.0),
           "COST max == min = 50");

    const double unrounded = k03::normalizeCostScore(1.0, 0.0, 3.0);
    expect(almostEqual(unrounded, 200.0 / 3.0),
           "COST menyimpan presisi internal tanpa pembulatan");
}

void testCalculateM1Manual() {
    const k03::Candidate candidate =
        makeCandidate("MANUAL", "ORGANIK", 50.0, "RESIDU");
    const k03::M1Result result = k03::calculateM1(candidate, 0.0, 100.0);
    expect(result.status == k03::M1Status::OK, "M1 manual status OK");
    expect(almostEqual(result.scores.jenis, 100.0), "M1 manual jenis = 100");
    expect(almostEqual(result.scores.kontaminasi, 50.0),
           "M1 manual kontaminasi = 50");
    expect(almostEqual(result.scores.karakteristik, 30.0),
           "M1 manual karakteristik = 30");
    expect(almostEqual(result.scores.total, 71.0), "M1 manual total = 71.00");
}

void testCalculateM1Boundaries() {
    const k03::Candidate organic =
        makeCandidate("BATAS-1", "ORGANIK", 0.0, "MUDAH_TERURAI");
    const k03::M1Result organicResult =
        k03::calculateM1(organic, 0.0, 100.0);
    expect(organicResult.status == k03::M1Status::OK &&
               almostEqual(organicResult.scores.total, 100.0),
           "M1 batas ORGANIK/0/MUDAH = 100.00");

    const k03::Candidate residu =
        makeCandidate("BATAS-2", "RESIDU", 100.0, "RESIDU");
    const k03::M1Result residuResult = k03::calculateM1(residu, 0.0, 100.0);
    expect(residuResult.status == k03::M1Status::OK &&
               almostEqual(residuResult.scores.total, 18.5),
           "M1 batas RESIDU/100/RESIDU = 18.50");

    const k03::Candidate b3 =
        makeCandidate("BATAS-3", "B3", 70.0, "BERBAHAYA");
    const k03::M1Result b3Result = k03::calculateM1(b3, 0.0, 100.0);
    expect(b3Result.status == k03::M1Status::OK &&
               almostEqual(b3Result.scores.total, 9.0),
           "M1 batas B3/70/BERBAHAYA = 9.00");
}

void testCalculateM1RejectsInvalidInputs() {
    const k03::Candidate notValid =
        makeCandidate("X1", "ORGANIK", 10.0, "MUDAH_TERURAI",
                      k03::RecordStatus::INVALID);
    expect(k03::calculateM1(notValid, 0.0, 100.0).status ==
               k03::M1Status::NOT_VALID,
           "M1 menolak status bukan VALID");

    const k03::Candidate missing =
        makeCandidate("X2", "ORGANIK", std::nullopt, "MUDAH_TERURAI");
    expect(k03::calculateM1(missing, 0.0, 100.0).status ==
               k03::M1Status::MISSING_FIELD,
           "M1 menolak field kontaminasi kosong");

    const k03::Candidate unknownJenis =
        makeCandidate("X3", "TIDAK_DIKENAL", 10.0, "MUDAH_TERURAI");
    expect(k03::calculateM1(unknownJenis, 0.0, 100.0).status ==
               k03::M1Status::UNKNOWN_JENIS,
           "M1 menolak jenis tak dikenal");

    const k03::Candidate unknownKarakteristik =
        makeCandidate("X4", "ORGANIK", 10.0, "SULIT_TERURAI");
    expect(k03::calculateM1(unknownKarakteristik, 0.0, 100.0).status ==
               k03::M1Status::UNKNOWN_KARAKTERISTIK,
           "M1 menolak karakteristik tak dikenal");
}

void testBatchEmpty() {
    k03::CandidateList list;
    const k03::M1BatchResult result = k03::calculateM1ForValidRecords(list);
    expect(result.validCount == 0 && result.calculatedCount == 0 &&
               result.failedCount == 0 && !result.rangeAvailable,
           "batch M1 kosong aman");
}

void testBatchConstantRange() {
    k03::CandidateList list;
    appendCandidate(
        list, makeCandidate("SAMA-1", "ORGANIK", 25.0, "MUDAH_TERURAI"));
    appendCandidate(
        list, makeCandidate("SAMA-2", "ORGANIK", 25.0, "MUDAH_TERURAI"));

    const k03::M1BatchResult result = k03::calculateM1ForValidRecords(list);
    expect(result.validCount == 2 && result.calculatedCount == 2 &&
               result.failedCount == 0 && result.rangeAvailable,
           "batch M1 dua record terhitung");
    expect(almostEqual(result.minimumKontaminasi, 25.0) &&
               almostEqual(result.maximumKontaminasi, 25.0),
           "batch M1 rentang min == max");

    const k03::Node* first = list.findNodeById("SAMA-1");
    expect(first != nullptr && first->data.m1Calculated &&
               almostEqual(first->data.skorKontaminasi, 50.0) &&
               almostEqual(first->data.m1, 85.0),
           "batch M1 min == max memberi COST 50 dan M1 85.00");
}

void testBatchMarksUnscoreableRecords() {
    k03::CandidateList list;
    appendCandidate(
        list, makeCandidate("OK-1", "ORGANIK", 10.0, "MUDAH_TERURAI"));
    appendCandidate(
        list, makeCandidate("UNKNOWN-1", "ORGANIK", 20.0, "SULIT_TERURAI"));
    appendCandidate(
        list, makeCandidate("MISSING-1", "ORGANIK", std::nullopt,
                            "MUDAH_TERURAI"));

    const k03::M1BatchResult result = k03::calculateM1ForValidRecords(list);
    expect(result.validCount == 3 && result.calculatedCount == 1 &&
               result.failedCount == 2,
           "batch M1 menghitung yang valid dan menolak yang tidak bisa diskor");
    expect(!result.firstError.empty(), "batch M1 mencatat kesalahan pertama");

    const k03::Node* valid = list.findNodeById("OK-1");
    expect(valid != nullptr && valid->data.m1Calculated &&
               almostEqual(valid->data.m1, 85.0),
           "batch M1 record valid tetap terhitung");

    const k03::Node* unknown = list.findNodeById("UNKNOWN-1");
    expect(unknown != nullptr &&
               unknown->data.status == k03::RecordStatus::INVALID &&
               !unknown->data.m1Calculated &&
               unknown->data.statusReason.find("M1") != std::string::npos,
           "batch M1 kategori tak dikenal menjadi INVALID tanpa skor");

    const k03::Node* missing = list.findNodeById("MISSING-1");
    expect(missing != nullptr &&
               missing->data.status == k03::RecordStatus::DATA_INCOMPLETE &&
               !missing->data.m1Calculated &&
               missing->data.statusReason.find("M1") != std::string::npos,
           "batch M1 field kosong menjadi DATA_INCOMPLETE tanpa skor");
}

void testDatasetIntegration() {
    k03::CandidateList list;
    k03::LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 30;
    const k03::LoadResult load =
        k03::loadCsv("data/dataset_synthetic.csv", list, options);
    expect(load.ok && load.recordsLoaded == 30,
           "dataset 30 record dimuat untuk M1");
    if (!load.ok) {
        return;
    }

    const k03::M1BatchResult result = k03::calculateM1ForValidRecords(list);
    expect(result.validCount == 30 && result.calculatedCount == 30 &&
               result.failedCount == 0,
           "batch M1 menghitung 30/30 record dataset");
    expect(result.rangeAvailable &&
               almostEqual(result.minimumKontaminasi, 0.0) &&
               almostEqual(result.maximumKontaminasi, 100.0),
           "batch M1 dataset memakai rentang kontaminasi 0..100");

    const k03::Node* first = list.findNodeById("K03-001");
    expect(first != nullptr && first->data.m1Calculated &&
               almostEqual(first->data.skorJenis, 75.0) &&
               almostEqual(first->data.skorKontaminasi, 98.0) &&
               almostEqual(first->data.skorKarakteristik, 80.0) &&
               almostEqual(first->data.m1, 82.9),
           "M1 K03-001 = 82.90");

    const k03::Node* second = list.findNodeById("K03-002");
    expect(second != nullptr && second->data.m1Calculated &&
               almostEqual(second->data.m1, 100.0),
           "M1 K03-002 = 100.00");

    const k03::Node* third = list.findNodeById("K03-003");
    expect(third != nullptr && third->data.m1Calculated &&
               almostEqual(third->data.m1, 18.5),
           "M1 K03-003 = 18.50");

    const k03::Node* fourth = list.findNodeById("K03-004");
    expect(fourth != nullptr && fourth->data.m1Calculated &&
               almostEqual(fourth->data.m1, 9.0),
           "M1 K03-004 = 9.00");

    const k03::M1BatchResult rerun = k03::calculateM1ForValidRecords(list);
    const k03::Node* rerunFirst = list.findNodeById("K03-001");
    expect(rerun.calculatedCount == 30 && rerunFirst != nullptr &&
               almostEqual(rerunFirst->data.m1, 82.9),
           "batch M1 dapat dihitung ulang secara stabil");
}

void testWeightConstants() {
    expect(k03::kJenisWeightPercent == 50 &&
               k03::kKontaminasiWeightPercent == 30 &&
               k03::kKarakteristikWeightPercent == 20 &&
               k03::kJenisWeightPercent + k03::kKontaminasiWeightPercent +
                       k03::kKarakteristikWeightPercent ==
                   100,
           "bobot M1 tetap 50/30/20 dan berjumlah 100");
}

}  // namespace

int main() {
    testWeightConstants();
    testJenisMapping();
    testKarakteristikMapping();
    testNormalizeCost();
    testCalculateM1Manual();
    testCalculateM1Boundaries();
    testCalculateM1RejectsInvalidInputs();
    testBatchEmpty();
    testBatchConstantRange();
    testBatchMarksUnscoreableRecords();
    testDatasetIntegration();

    std::cout << "\nM1 checks: " << checks << ", failures: " << failures
              << '\n';
    return failures == 0 ? 0 : 1;
}
