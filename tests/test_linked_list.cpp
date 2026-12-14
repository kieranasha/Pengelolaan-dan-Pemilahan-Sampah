#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "model.hpp"
#include "validation.hpp"

#include <cmath>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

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

k03::Candidate makeValid(const std::string& id, double volume = 100.0) {
    k03::Candidate candidate;
    candidate.id = id;
    candidate.jenisSampah = "ORGANIK";
    candidate.kontaminasiPersen = 10.0;
    candidate.karakteristikMaterial = "MUDAH_TERURAI";
    candidate.tingkatBahaya = 0;
    candidate.potensiDaurUlangPersen = 50.0;
    candidate.volumeKgPerHari = volume;
    candidate.status = k03::RecordStatus::VALID;
    return candidate;
}

bool near(double left, double right) {
    return std::fabs(left - right) < 1e-9;
}

void testEmptyList() {
    k03::CandidateList list;
    std::string error;
    expect(list.empty(), "kosong: empty true");
    expect(list.count() == 0, "kosong: count 0");
    expect(list.head() == nullptr, "kosong: head null");
    expect(list.findNodeById("X") == nullptr, "kosong: find null");
    expect(!list.updateById("X", makeValid("X"), error),
           "kosong: update gagal");
    expect(!list.deleteById("X"), "kosong: delete gagal");
}

void testOneRecord() {
    k03::CandidateList list;
    std::string error;
    expect(list.append(makeValid("A"), error), "satu: append berhasil");
    expect(list.count() == 1, "satu: count 1");
    expect(!list.empty(), "satu: empty false");
    const k03::Node* node = list.findNodeById("A");
    expect(node != nullptr && node->data.id == "A", "satu: find A");
    expect(node != nullptr && node->next == nullptr, "satu: next null");
    expect(list.containsId("A"), "satu: contains A");
    expect(!list.containsId("B"), "satu: tidak contains B");
}

void testManyAndDuplicate() {
    k03::CandidateList list;
    std::string error;
    expect(list.append(makeValid("A"), error), "banyak: append A");
    expect(list.append(makeValid("B"), error), "banyak: append B");
    expect(list.append(makeValid("C"), error), "banyak: append C");
    expect(list.count() == 3, "banyak: count 3");

    const std::vector<k03::Candidate> values = list.toVector();
    expect(values.size() == 3 && values[0].id == "A" && values[1].id == "B" &&
               values[2].id == "C",
           "banyak: urutan A-B-C");

    const k03::Node* head = list.head();
    expect(head != nullptr && head->data.id == "A", "banyak: head A");
    expect(head != nullptr && head->next != nullptr &&
               head->next->data.id == "B",
           "banyak: head->next B");

    error.clear();
    expect(!list.append(makeValid("A"), error), "duplikat: append ditolak");
    expect(error.find("duplikat") != std::string::npos,
           "duplikat: pesan error");
    expect(list.count() == 3, "duplikat: count tetap 3");
}

void testUpdate() {
    k03::CandidateList list;
    std::string error;
    list.append(makeValid("A"), error);
    list.append(makeValid("B"), error);

    k03::Candidate updated = makeValid("A", 250.0);
    updated.jenisSampah = "RESIDU";
    expect(list.updateById("A", updated, error), "ubah: A berhasil");
    const k03::Node* node = list.findNodeById("A");
    expect(node != nullptr && node->data.jenisSampah == "RESIDU" &&
               node->data.volumeKgPerHari.has_value() &&
               near(*node->data.volumeKgPerHari, 250.0),
           "ubah: data A berubah");

    error.clear();
    expect(!list.updateById("X", makeValid("X"), error),
           "ubah: ID tidak ditemukan ditolak");
    expect(error.find("tidak ditemukan") != std::string::npos,
           "ubah: pesan tidak ditemukan");

    error.clear();
    expect(!list.updateById("A", makeValid("B"), error),
           "ubah: ID duplikat ditolak");
    expect(error.find("duplikat") != std::string::npos,
           "ubah: pesan duplikat");
    node = list.findNodeById("A");
    expect(node != nullptr && node->data.id == "A",
           "ubah: A tetap ada setelah duplikat");

    k03::Candidate emptyId = makeValid("");
    error.clear();
    expect(!list.updateById("A", emptyId, error), "ubah: ID kosong ditolak");
    expect(error.find("kosong") != std::string::npos,
           "ubah: pesan ID kosong");
}

void testDeleteHeadMiddleTail() {
    k03::CandidateList list;
    std::string error;
    list.append(makeValid("A"), error);
    list.append(makeValid("B"), error);
    list.append(makeValid("C"), error);

    expect(list.deleteById("A"), "hapus: head A");
    expect(list.count() == 2, "hapus: count 2 setelah head");
    const k03::Node* head = list.head();
    expect(head != nullptr && head->data.id == "B",
           "hapus: head menjadi B");
    expect(list.findNodeById("A") == nullptr, "hapus: A hilang");

    expect(list.deleteById("B"), "hapus: tengah B");
    expect(list.count() == 1, "hapus: count 1 setelah tengah");
    head = list.head();
    expect(head != nullptr && head->data.id == "C",
           "hapus: head menjadi C");

    expect(list.deleteById("C"), "hapus: tail C");
    expect(list.empty() && list.count() == 0 && list.head() == nullptr,
           "hapus: list kosong setelah tail");
    expect(!list.deleteById("C"), "hapus: C sudah tidak ada");
}

void testClearMoveSwap() {
    k03::CandidateList list;
    std::string error;
    list.append(makeValid("A"), error);
    list.append(makeValid("B"), error);
    list.clear();
    expect(list.empty() && list.count() == 0 && list.head() == nullptr,
           "clear: list kosong");

    list.append(makeValid("A"), error);
    list.append(makeValid("B"), error);
    k03::CandidateList moved(std::move(list));
    expect(list.empty() && list.count() == 0, "move: sumber kosong");
    expect(moved.count() == 2 && moved.findNodeById("A") != nullptr,
           "move: tujuan berisi data");

    k03::CandidateList assigned;
    assigned.append(makeValid("Z"), error);
    assigned = std::move(moved);
    expect(moved.empty(), "move assignment: sumber kosong");
    expect(assigned.count() == 2 && assigned.findNodeById("Z") == nullptr,
           "move assignment: data lama diganti");

    k03::CandidateList left;
    k03::CandidateList right;
    left.append(makeValid("L"), error);
    right.append(makeValid("R"), error);
    left.swap(right);
    expect(left.count() == 1 && left.findNodeById("R") != nullptr,
           "swap: kiri berisi R");
    expect(right.count() == 1 && right.findNodeById("L") != nullptr,
           "swap: kanan berisi L");
}

void testValidation() {
    k03::RawRecord raw{"V1", "ORGANIK", "10.00", "MUDAH_TERURAI", "0",
                       "50.00", "100.00"};
    k03::ValidationResult valid = k03::classifyRecord(raw);
    expect(valid.storable && valid.candidate.status == k03::RecordStatus::VALID,
           "validasi: record valid");
    expect(valid.candidate.kontaminasiPersen.has_value() &&
               near(*valid.candidate.kontaminasiPersen, 10.0),
           "validasi: nilai kontaminasi tersimpan");

    k03::RawRecord incomplete{"I1", "ORGANIK", "", "MUDAH_TERURAI", "0",
                              "50.00", "100.00"};
    k03::ValidationResult incompleteResult = k03::classifyRecord(incomplete);
    expect(incompleteResult.storable &&
               incompleteResult.candidate.status ==
                   k03::RecordStatus::DATA_INCOMPLETE,
           "validasi: data kosong menjadi DATA_INCOMPLETE");
    expect(!incompleteResult.candidate.kontaminasiPersen.has_value(),
           "validasi: data kosong bukan 0");

    k03::RawRecord range{"R1", "RESIDU", "150.00", "RESIDU", "2", "5.00",
                         "50.00"};
    k03::ValidationResult rangeResult = k03::classifyRecord(range);
    expect(rangeResult.storable &&
               rangeResult.candidate.status == k03::RecordStatus::INVALID,
           "validasi: di luar rentang menjadi INVALID");
    expect(rangeResult.candidate.kontaminasiPersen.has_value() &&
               near(*rangeResult.candidate.kontaminasiPersen, 150.0),
           "validasi: nilai invalid tetap terlihat");

    k03::RawRecord unknown{"U1", "TIDAK_DIKENAL", "10.00", "MUDAH_TERURAI",
                           "0", "50.00", "100.00"};
    k03::ValidationResult unknownResult = k03::classifyRecord(unknown);
    expect(unknownResult.storable &&
               unknownResult.candidate.status == k03::RecordStatus::INVALID,
           "validasi: kategori tak dikenal INVALID");

    k03::RawRecord parseFailure{"P1", "ORGANIK", "abc", "MUDAH_TERURAI", "0",
                                "50.00", "100.00"};
    k03::ValidationResult parseResult = k03::classifyRecord(parseFailure);
    expect(!parseResult.storable && parseResult.hasParseFailure &&
               parseResult.candidate.status == k03::RecordStatus::INVALID,
           "validasi: gagal parse tidak storable");

    k03::RawRecord emptyId{"", "ORGANIK", "10.00", "MUDAH_TERURAI", "0",
                           "50.00", "100.00"};
    k03::ValidationResult emptyIdResult = k03::classifyRecord(emptyId);
    expect(!emptyIdResult.storable &&
               emptyIdResult.candidate.status ==
                   k03::RecordStatus::DATA_INCOMPLETE,
           "validasi: ID kosong tidak storable");
}

void testDatasetLoad() {
    k03::CandidateList list;
    k03::LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 30;
    const k03::LoadResult result =
        k03::loadCsv("data/dataset_synthetic.csv", list, options);
    expect(result.ok, "dataset: load berhasil");
    expect(result.recordsLoaded == 30, "dataset: recordsLoaded 30");
    expect(list.count() == 30, "dataset: count 30");
    expect(list.head() != nullptr && list.head()->data.id == "K03-001",
           "dataset: head K03-001");

    bool allValid = true;
    const k03::Node* current = list.head();
    while (current != nullptr) {
        if (current->data.status != k03::RecordStatus::VALID) {
            allValid = false;
        }
        current = current->next;
    }
    expect(allValid, "dataset: semua status VALID");
    expect(list.findNodeById("K03-002") != nullptr,
           "dataset: K03-002 dapat ditemukan");
    expect(list.findNodeById("TIDAK-ADA") == nullptr,
           "dataset: ID tidak ada mengembalikan null");
}

void testLoaderFailuresAreTransactional() {
    k03::CandidateList target;
    std::string error;
    target.append(makeValid("TETAP"), error);

    k03::LoadOptions options;
    options.requireAllValid = true;

    const k03::LoadResult parseResult =
        k03::loadCsv("tests/fixtures/parse_error.csv", target, options);
    expect(!parseResult.ok, "parse error: load gagal");
    expect(parseResult.errorLine == 3, "parse error: nomor baris 3");
    expect(parseResult.error.find("baris 3") != std::string::npos,
           "parse error: pesan memuat baris 3");
    expect(target.count() == 1 && target.findNodeById("TETAP") != nullptr,
           "parse error: data lama utuh");

    const k03::LoadResult duplicateResult =
        k03::loadCsv("tests/fixtures/duplicate_id.csv", target, options);
    expect(!duplicateResult.ok, "duplikat file: load gagal");
    expect(duplicateResult.errorLine == 3, "duplikat file: baris 3");
    expect(target.count() == 1 && target.findNodeById("TETAP") != nullptr,
           "duplikat file: data lama utuh");

    const k03::LoadResult strictResult =
        k03::loadCsv("tests/fixtures/non_valid_records.csv", target, options);
    expect(!strictResult.ok, "strict non-valid: load gagal");
    expect(strictResult.errorLine == 2, "strict non-valid: baris 2");
    expect(target.count() == 1 && target.findNodeById("TETAP") != nullptr,
           "strict non-valid: data lama utuh");

    k03::LoadOptions lenient;
    lenient.requireAllValid = false;
    lenient.expectedCount = 2;
    const k03::LoadResult lenientResult =
        k03::loadCsv("tests/fixtures/non_valid_records.csv", target, lenient);
    expect(lenientResult.ok, "lenient: load berhasil");
    expect(target.count() == 2, "lenient: count 2");
    const k03::Node* invalid = target.findNodeById("F101");
    expect(invalid != nullptr &&
               invalid->data.status == k03::RecordStatus::INVALID,
           "lenient: F101 INVALID");
    const k03::Node* incomplete = target.findNodeById("F102");
    expect(incomplete != nullptr &&
               incomplete->data.status ==
                   k03::RecordStatus::DATA_INCOMPLETE,
           "lenient: F102 DATA_INCOMPLETE");

    k03::CandidateList missing;
    const k03::LoadResult missingResult =
        k03::loadCsv("tests/fixtures/tidak_ada.csv", missing, options);
    expect(!missingResult.ok, "file tidak ada: load gagal");
    expect(missingResult.error.find("tidak dapat membuka") !=
               std::string::npos,
           "file tidak ada: pesan error");
}

void testExpectedCountMismatch() {
    k03::CandidateList target;
    k03::LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 29;
    const k03::LoadResult result =
        k03::loadCsv("data/dataset_synthetic.csv", target, options);
    expect(!result.ok, "jumlah salah: load gagal");
    expect(result.error.find("seharusnya 29") != std::string::npos,
           "jumlah salah: pesan error");
    expect(target.empty(), "jumlah salah: target tetap kosong");
}

}  // namespace

int main() {
    testEmptyList();
    testOneRecord();
    testManyAndDuplicate();
    testUpdate();
    testDeleteHeadMiddleTail();
    testClearMoveSwap();
    testValidation();
    testDatasetLoad();
    testLoaderFailuresAreTransactional();
    testExpectedCountMismatch();

    std::cout << "\nRingkasan: " << checks << " pemeriksaan, " << failures
              << " gagal\n";
    return failures == 0 ? 0 : 1;
}
