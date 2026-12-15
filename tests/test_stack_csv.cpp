#include "activity_stack.hpp"
#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "model.hpp"
#include "validation.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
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

bool near(double left, double right) {
    return std::fabs(left - right) < 1e-12;
}

std::string tempDirectory() {
    const char* fromEnv = std::getenv("TMPDIR");
    if (fromEnv != nullptr && fromEnv[0] != '\0') {
        return fromEnv;
    }
    return "/tmp";
}

std::string tempPath(const std::string& name) {
    return tempDirectory() + "/" + name;
}

k03::Activity makeActivity(k03::ActivityKind kind, const std::string& aksi,
                           const std::string& detail) {
    k03::Activity activity;
    activity.kind = kind;
    activity.aksi = aksi;
    activity.detail = detail;
    return activity;
}

k03::Candidate makeValid(const std::string& id, double volume = 100.0,
                         double kontaminasi = 10.0,
                         double potensi = 50.0) {
    k03::Candidate candidate;
    candidate.id = id;
    candidate.jenisSampah = "ORGANIK";
    candidate.kontaminasiPersen = kontaminasi;
    candidate.karakteristikMaterial = "MUDAH_TERURAI";
    candidate.tingkatBahaya = 0;
    candidate.potensiDaurUlangPersen = potensi;
    candidate.volumeKgPerHari = volume;
    candidate.status = k03::RecordStatus::VALID;
    return candidate;
}

std::string printable(const std::string& value) {
    std::string result = value;
    for (char& ch : result) {
        if (ch == '\n' || ch == '\r') {
            ch = ' ';
        }
    }
    return result;
}

std::string readFile(const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

bool writeFile(const std::string& path, const std::string& content) {
    std::ofstream output(path, std::ios::out | std::ios::trunc | std::ios::binary);
    if (!output) {
        return false;
    }
    output << content;
    output.close();
    return !output.fail();
}

void removeFile(const std::string& path) {
    std::remove(path.c_str());
}

bool sameDouble(const std::optional<double>& left,
                const std::optional<double>& right) {
    if (left.has_value() != right.has_value()) {
        return false;
    }
    if (!left.has_value()) {
        return true;
    }
    return near(*left, *right);
}

bool sameInt(const std::optional<int>& left, const std::optional<int>& right) {
    if (left.has_value() != right.has_value()) {
        return false;
    }
    return !left.has_value() || *left == *right;
}

bool sameCandidate(const k03::Candidate& left, const k03::Candidate& right) {
    return left.id == right.id && left.jenisSampah == right.jenisSampah &&
           sameDouble(left.kontaminasiPersen, right.kontaminasiPersen) &&
           left.karakteristikMaterial == right.karakteristikMaterial &&
           sameInt(left.tingkatBahaya, right.tingkatBahaya) &&
           sameDouble(left.potensiDaurUlangPersen,
                      right.potensiDaurUlangPersen) &&
           sameDouble(left.volumeKgPerHari, right.volumeKgPerHari) &&
           left.status == right.status;
}

void appendCandidate(k03::CandidateList& list, const k03::Candidate& candidate) {
    std::string error;
    expect(list.append(candidate, error), "append " + printable(candidate.id));
}

void testStackEmpty() {
    k03::ActivityStack stack;
    k03::Activity out;
    expect(stack.isEmpty(), "stack kosong: isEmpty");
    expect(!stack.isFull(), "stack kosong: tidak penuh");
    expect(stack.size() == 0, "stack kosong: size 0");
    expect(stack.capacity() == 100, "stack kosong: kapasitas 100");
    expect(stack.peek() == nullptr, "stack kosong: peek null");
    expect(stack.fromTop(0) == nullptr, "stack kosong: fromTop null");
    expect(!stack.pop(out), "stack kosong: pop underflow");
}

void testStackLifo() {
    k03::ActivityStack stack;
    expect(stack.push(makeActivity(k03::ActivityKind::ADD, "TAMBAH", "A")),
           "stack: push A");
    expect(stack.push(makeActivity(k03::ActivityKind::UPDATE, "UBAH", "B")),
           "stack: push B");
    expect(stack.push(makeActivity(k03::ActivityKind::DELETE, "HAPUS", "C")),
           "stack: push C");
    expect(stack.size() == 3, "stack: size 3");
    expect(!stack.isEmpty(), "stack: tidak kosong");

    const k03::Activity* top = stack.peek();
    expect(top != nullptr && top->detail == "C", "stack: peek C teratas");
    expect(stack.fromTop(0) != nullptr && stack.fromTop(0)->detail == "C",
           "stack: fromTop 0 C");
    expect(stack.fromTop(1) != nullptr && stack.fromTop(1)->detail == "B",
           "stack: fromTop 1 B");
    expect(stack.fromTop(2) != nullptr && stack.fromTop(2)->detail == "A",
           "stack: fromTop 2 A");
    expect(stack.fromTop(3) == nullptr, "stack: fromTop 3 null");

    k03::Activity out;
    expect(stack.pop(out) && out.detail == "C", "stack: pop C LIFO");
    expect(stack.pop(out) && out.detail == "B", "stack: pop B LIFO");
    expect(stack.pop(out) && out.detail == "A", "stack: pop A LIFO");
    expect(stack.isEmpty() && stack.size() == 0, "stack: kosong setelah pop");
    expect(!stack.pop(out), "stack: pop underflow setelah kosong");
}

void testStackOverflowAndClear() {
    k03::ActivityStack stack;
    for (std::size_t i = 0; i < k03::ActivityStack::kCapacity; ++i) {
        const bool pushed =
            stack.push(makeActivity(k03::ActivityKind::ADD, "TAMBAH",
                                    "ID-" + std::to_string(i)));
        if (!pushed) {
            expect(false, "stack: push sampai kapasitas");
            break;
        }
    }
    expect(stack.isFull(), "stack: penuh pada kapasitas 100");
    expect(stack.size() == k03::ActivityStack::kCapacity,
           "stack: size kapasitas");
    expect(!stack.push(makeActivity(k03::ActivityKind::SAVE, "SIMPAN",
                                    "EXTRA")),
           "stack: push ke-101 overflow ditolak");
    expect(stack.peek() != nullptr && stack.peek()->detail == "ID-99",
           "stack: data teratas tetap setelah overflow");

    k03::Activity out;
    expect(stack.pop(out) && out.detail == "ID-99", "stack: pop setelah overflow");
    expect(!stack.isFull(), "stack: tidak penuh setelah pop");
    expect(stack.push(makeActivity(k03::ActivityKind::SAVE, "SIMPAN", "EXTRA")),
           "stack: push lagi setelah ada ruang");
    stack.clear();
    expect(stack.isEmpty() && stack.size() == 0 && stack.peek() == nullptr,
           "stack: clear mengosongkan");
}

void testSaveLoadRoundTrip() {
    const std::string path = tempPath("k03_stage09_roundtrip.csv");
    removeFile(path);
    removeFile(path + ".tmp");

    k03::CandidateList source;
    appendCandidate(source, makeValid("K03-901"));
    appendCandidate(source, makeValid("K03-902", 12.345678901234567,
                                      0.1234567890123456, 99.98765432109876));
    appendCandidate(source,
                    makeValid("ID,1\"2\nBARIS-2", 456.7890123456789,
                              88.76543210987654, 0.0000000000001234));

    const k03::SaveResult saved = k03::saveCsv(path, source);
    expect(saved.ok, "round-trip: save berhasil");
    expect(saved.recordsWritten == 3, "round-trip: 3 record ditulis");

    const std::string content = readFile(path);
    expect(content.find("id,jenis_sampah,kontaminasi_persen,") == 0,
           "round-trip: header konsisten");
    expect(content.find("\"ID,1\"\"2\nBARIS-2\"") != std::string::npos,
           "round-trip: escaping koma, kutip, dan newline");

    k03::CandidateList loaded;
    k03::LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 3;
    const k03::LoadResult result = k03::loadCsv(path, loaded, options);
    expect(result.ok, "round-trip: load berhasil");
    expect(result.recordsLoaded == 3 && loaded.count() == 3,
           "round-trip: jumlah record sama");

    const std::vector<k03::Candidate> before = source.toVector();
    const std::vector<k03::Candidate> after = loaded.toVector();
    expect(before.size() == after.size(), "round-trip: ukuran vektor sama");
    bool allSame = before.size() == after.size();
    for (std::size_t i = 0; i < before.size() && i < after.size(); ++i) {
        if (!sameCandidate(before[i], after[i])) {
            allSame = false;
        }
    }
    expect(allSame, "round-trip: seluruh field sama tanpa pembulatan");
    expect(loaded.findNodeById("ID,1\"2\nBARIS-2") != nullptr,
           "round-trip: ID dengan karakter khusus ditemukan");
    expect(readFile(path + ".tmp").empty(), "round-trip: file sementara dibersihkan");

    removeFile(path);
}

void testSaveRejectsInvalidAndEmpty() {
    const std::string path = tempPath("k03_stage09_atomic.csv");
    removeFile(path);

    k03::CandidateList source;
    appendCandidate(source, makeValid("K03-910"));
    const k03::SaveResult first = k03::saveCsv(path, source);
    expect(first.ok && first.recordsWritten == 1, "atomic: save awal berhasil");

    k03::Candidate invalid = makeValid("K03-911");
    invalid.status = k03::RecordStatus::INVALID;
    invalid.statusReason = "kontaminasi_persen di luar rentang";
    appendCandidate(source, invalid);

    const k03::SaveResult rejected = k03::saveCsv(path, source);
    expect(!rejected.ok, "atomic: save dengan record INVALID ditolak");
    expect(rejected.error.find("bukan VALID") != std::string::npos,
           "atomic: pesan menolak record non-VALID");
    expect(rejected.error.find("K03-911") != std::string::npos,
           "atomic: pesan menyebut ID bermasalah");
    expect(rejected.recordsWritten == 0, "atomic: tidak ada record ditulis");

    k03::CandidateList reloaded;
    k03::LoadOptions options;
    options.requireAllValid = true;
    const k03::LoadResult result = k03::loadCsv(path, reloaded, options);
    expect(result.ok && reloaded.count() == 1,
           "atomic: file target lama tetap utuh");
    expect(reloaded.findNodeById("K03-910") != nullptr,
           "atomic: record lama masih ada");
    removeFile(path);

    k03::CandidateList empty;
    const k03::SaveResult emptyResult = k03::saveCsv(path, empty);
    expect(!emptyResult.ok, "save kosong: ditolak");
    expect(emptyResult.error.find("tidak ada data") != std::string::npos,
           "save kosong: pesan jelas");

    k03::CandidateList target;
    appendCandidate(target, makeValid("K03-912"));
    const k03::SaveResult badPath =
        k03::saveCsv("/dev/null/k03_stage09.csv", target);
    expect(!badPath.ok, "save error tulis: ditolak");
    expect(badPath.error.find("tidak dapat membuka file tulis") !=
               std::string::npos,
           "save error tulis: pesan jelas");
}

void testLoadFailuresTransactional() {
    const std::string emptyPath = tempPath("k03_stage09_empty.csv");
    const std::string headerPath = tempPath("k03_stage09_bad_header.csv");
    const std::string quotePath = tempPath("k03_stage09_unclosed_quote.csv");
    removeFile(emptyPath);
    removeFile(headerPath);
    removeFile(quotePath);

    k03::CandidateList target;
    appendCandidate(target, makeValid("TETAP"));

    const k03::LoadResult missing =
        k03::loadCsv(tempPath("k03_stage09_tidak_ada.csv"), target);
    expect(!missing.ok, "load tidak ada: gagal");
    expect(missing.error.find("tidak dapat membuka file") != std::string::npos,
           "load tidak ada: pesan jelas");
    expect(target.count() == 1 && target.findNodeById("TETAP") != nullptr,
           "load tidak ada: data lama utuh");

    expect(writeFile(emptyPath, ""), "fixture kosong: dibuat");
    const k03::LoadResult empty = k03::loadCsv(emptyPath, target);
    expect(!empty.ok, "load kosong: gagal");
    expect(empty.error.find("file kosong") != std::string::npos,
           "load kosong: pesan jelas");
    expect(target.count() == 1, "load kosong: data lama utuh");

    expect(writeFile(headerPath, "id,salah,header\n"), "fixture header: dibuat");
    const k03::LoadResult header = k03::loadCsv(headerPath, target);
    expect(!header.ok, "load header salah: gagal");
    expect(header.errorLine == 1, "load header salah: baris 1");
    expect(target.count() == 1, "load header salah: data lama utuh");

    expect(writeFile(quotePath,
                     "id,jenis_sampah,kontaminasi_persen,"
                     "karakteristik_material,tingkat_bahaya,"
                     "potensi_daur_ulang_persen,volume_kg_per_hari,"
                     "data_origin,seed\n"
                     "F001,\"ORGANIK,10.00,MUDAH_TERURAI,0,50.00,100.00,"
                     "SYNTHETIC,42\n"),
           "fixture kutip: dibuat");
    const k03::LoadResult quote = k03::loadCsv(quotePath, target);
    expect(!quote.ok, "load kutip tidak ditutup: gagal");
    expect(quote.errorLine == 2, "load kutip tidak ditutup: baris 2");
    expect(quote.error.find("tanda kutip") != std::string::npos,
           "load kutip tidak ditutup: pesan jelas");
    expect(target.count() == 1, "load kutip tidak ditutup: data lama utuh");

    k03::LoadOptions strict;
    strict.requireAllValid = true;
    const k03::LoadResult missingFields =
        k03::loadCsv("tests/fixtures/parse_error.csv", target, strict);
    expect(!missingFields.ok, "load field kurang: gagal");
    expect(missingFields.errorLine == 3, "load field kurang: baris 3");
    expect(target.count() == 1, "load field kurang: data lama utuh");

    const k03::LoadResult duplicate =
        k03::loadCsv("tests/fixtures/duplicate_id.csv", target, strict);
    expect(!duplicate.ok, "load duplikat: gagal");
    expect(duplicate.errorLine == 3, "load duplikat: baris 3");
    expect(target.count() == 1, "load duplikat: data lama utuh");

    const k03::LoadResult nonValid =
        k03::loadCsv("tests/fixtures/non_valid_records.csv", target, strict);
    expect(!nonValid.ok, "load non-VALID: gagal");
    expect(nonValid.errorLine == 2, "load non-VALID: baris 2");
    expect(target.count() == 1, "load non-VALID: data lama utuh");

    removeFile(emptyPath);
    removeFile(headerPath);
    removeFile(quotePath);
}

}  // namespace

int main() {
    testStackEmpty();
    testStackLifo();
    testStackOverflowAndClear();
    testSaveLoadRoundTrip();
    testSaveRejectsInvalidAndEmpty();
    testLoadFailuresTransactional();

    std::cout << "\nChecks: " << checks << ", failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
