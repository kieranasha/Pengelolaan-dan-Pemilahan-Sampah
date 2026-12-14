#include "algorithms.hpp"
#include "linked_list.hpp"
#include "model.hpp"
#include "ranking.hpp"

#include <iostream>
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

k03::Candidate makeScored(const std::string& id, double score, double m1,
                          const std::string& jenis = "ORGANIK") {
    k03::Candidate candidate;
    candidate.id = id;
    candidate.jenisSampah = jenis;
    candidate.kontaminasiPersen = 10.0;
    candidate.karakteristikMaterial = "MUDAH_TERURAI";
    candidate.tingkatBahaya = 0;
    candidate.potensiDaurUlangPersen = 50.0;
    candidate.volumeKgPerHari = 100.0;
    candidate.status = k03::RecordStatus::VALID;
    candidate.skorAkhir = score;
    candidate.m1 = m1;
    candidate.m2 = 0.0;
    candidate.scored = true;
    return candidate;
}

std::vector<std::string> idsOf(const k03::CandidateList& list) {
    std::vector<std::string> ids;
    const k03::Node* current = list.head();
    while (current != nullptr) {
        ids.push_back(current->data.id);
        current = current->next;
    }
    return ids;
}

bool idsEqual(const std::vector<std::string>& actual,
              const std::vector<std::string>& expected) {
    return actual == expected;
}

void testEmpty() {
    k03::CandidateList list;
    k03::selectionSortByPriority(list);
    expect(list.empty() && list.count() == 0, "kosong: sort aman");
    expect(k03::linearSearchById(list, "X") == nullptr,
           "kosong: search ID null");
    expect(k03::linearSearchByJenis(list, "ORGANIK") == nullptr,
           "kosong: search jenis null");

    std::ostringstream out;
    k03::showRanking(list, out, true, 0);
    const std::string text = out.str();
    expect(text.find("Tidak ada record VALID") != std::string::npos,
           "kosong: ranking kosong");
    expect(text.find("[CALL] showRanking") != std::string::npos,
           "kosong: call trace tetap tercatat");
}

void testOne() {
    k03::CandidateList list;
    std::string error;
    list.append(makeScored("A", 50.0, 10.0), error);
    k03::selectionSortByPriority(list);
    const std::vector<std::string> ids = idsOf(list);
    expect(idsEqual(ids, {"A"}), "satu: urutan tetap");
    expect(list.head() != nullptr &&
               list.head()->data.skorAkhir == 50.0,
           "satu: skor tetap");
}

void testReverseOrder() {
    k03::CandidateList list;
    std::string error;
    list.append(makeScored("A", 10.0, 1.0), error);
    list.append(makeScored("B", 20.0, 1.0), error);
    list.append(makeScored("C", 30.0, 1.0), error);

    k03::selectionSortByPriority(list);
    expect(idsEqual(idsOf(list), {"C", "B", "A"}),
           "terbalik: skor menurun C-B-A");

    const std::vector<k03::Candidate> values = list.toVector();
    expect(values.size() == 3 && values[0].id == "C" &&
               values[0].skorAkhir == 30.0 && values[1].id == "B" &&
               values[1].skorAkhir == 20.0 && values[2].id == "A" &&
               values[2].skorAkhir == 10.0,
           "terbalik: seluruh record ikut tertukar");
}

void testTieBreak() {
    k03::CandidateList list;
    std::string error;
    list.append(makeScored("A", 80.0, 60.0), error);
    list.append(makeScored("B", 80.0, 70.0), error);
    list.append(makeScored("C", 80.0, 70.0), error);
    list.append(makeScored("D", 90.0, 0.0), error);

    k03::selectionSortByPriority(list);
    expect(idsEqual(idsOf(list), {"D", "B", "C", "A"}),
           "seri: S turun, M1 turun, ID naik");
    expect(k03::priorityComesBefore(makeScored("A", 80.0, 60.0),
                                     makeScored("B", 80.0, 70.0)) == false,
           "komparator: M1 lebih rendah tidak mendahului");
    expect(k03::priorityComesBefore(makeScored("A", 80.0, 70.0),
                                     makeScored("B", 80.0, 70.0)) == true,
           "komparator: ID lebih kecil mendahului");
}

void testNonValidBottom() {
    k03::Candidate invalid = makeScored("I", 100.0, 100.0);
    invalid.status = k03::RecordStatus::INVALID;
    k03::Candidate valid = makeScored("V", 10.0, 10.0);

    k03::CandidateList list;
    std::string error;
    list.append(invalid, error);
    list.append(valid, error);

    k03::selectionSortByPriority(list);
    expect(idsEqual(idsOf(list), {"V", "I"}),
           "non-valid: tetap di bawah record VALID");
}

void testSearch() {
    k03::CandidateList list;
    std::string error;
    list.append(makeScored("A", 10.0, 1.0, "ORGANIK"), error);
    list.append(makeScored("B", 20.0, 1.0, "RESIDU"), error);
    list.append(makeScored("C", 30.0, 1.0, "ORGANIK"), error);

    const k03::Node* byId = k03::linearSearchById(list, "B");
    expect(byId != nullptr && byId->data.id == "B",
           "search ID: B ditemukan");
    expect(k03::linearSearchById(list, "Z") == nullptr,
           "search ID: Z tidak ditemukan");

    const k03::Node* byJenis = k03::linearSearchByJenis(list, "ORGANIK");
    expect(byJenis != nullptr && byJenis->data.id == "A",
           "search jenis: ORGANIK pertama A");
    expect(k03::linearSearchByJenis(list, "B3") == nullptr,
           "search jenis: B3 tidak ditemukan");

    const k03::CandidateList& constList = list;
    const k03::Node* constById = k03::linearSearchById(constList, "C");
    const k03::Node* constByJenis =
        k03::linearSearchByJenis(constList, "RESIDU");
    expect(constById != nullptr && constById->data.id == "C",
           "search const: ID C ditemukan");
    expect(constByJenis != nullptr && constByJenis->data.id == "B",
           "search const: RESIDU B ditemukan");
}

void testCallStackTrace() {
    k03::CandidateList list;
    std::string error;
    list.append(makeScored("A", 10.0, 1.0), error);
    list.append(makeScored("B", 30.0, 1.0), error);
    list.append(makeScored("C", 20.0, 1.0), error);

    std::ostringstream out;
    k03::showRanking(list, out, true, 0);
    const std::string text = out.str();

    const std::size_t showEnter = text.find("[CALL] showRanking");
    const std::size_t buildEnter = text.find("[CALL]   buildRanking");
    const std::size_t sortEnter =
        text.find("[CALL]     selectionSortByPriority");
    const std::size_t sortReturn =
        text.find("[RETURN]     selectionSortByPriority");
    const std::size_t buildReturn = text.find("[RETURN]   buildRanking");
    const std::size_t showReturn = text.find("[RETURN] showRanking");

    expect(showEnter != std::string::npos &&
               buildEnter != std::string::npos &&
               sortEnter != std::string::npos &&
               sortReturn != std::string::npos &&
               buildReturn != std::string::npos &&
               showReturn != std::string::npos,
           "call stack: semua frame tercatat");
    expect(showEnter < buildEnter && buildEnter < sortEnter &&
               sortEnter < sortReturn && sortReturn < buildReturn &&
               buildReturn < showReturn,
           "call stack: urutan masuk/keluar bersarang");
    expect(idsEqual(idsOf(list), {"B", "C", "A"}),
           "call stack: ranking tersortir setelah build");

    std::ostringstream silent;
    k03::showRanking(list, silent, false, 0);
    expect(silent.str().find("[CALL]") == std::string::npos,
           "call stack: trace dapat dimatikan");
}

void testBuildRankingCount() {
    k03::Candidate validA = makeScored("A", 10.0, 1.0);
    k03::Candidate validB = makeScored("B", 20.0, 1.0);
    k03::Candidate invalid = makeScored("I", 100.0, 100.0);
    invalid.status = k03::RecordStatus::INVALID;

    k03::CandidateList list;
    std::string error;
    list.append(validA, error);
    list.append(invalid, error);
    list.append(validB, error);

    std::ostringstream out;
    const std::size_t count = k03::buildRanking(list, out, false);
    expect(count == 2, "buildRanking: hanya menghitung VALID");
    expect(idsEqual(idsOf(list), {"B", "A", "I"}),
           "buildRanking: VALID tersortir, invalid di bawah");
}

}  // namespace

int main() {
    testEmpty();
    testOne();
    testReverseOrder();
    testTieBreak();
    testNonValidBottom();
    testSearch();
    testCallStackTrace();
    testBuildRankingCount();

    std::cout << "\nRingkasan: " << checks << " pemeriksaan, " << failures
              << " gagal\n";
    return failures == 0 ? 0 : 1;
}
