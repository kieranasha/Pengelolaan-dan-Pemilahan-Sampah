#include "algorithms.hpp"
#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "scoring.hpp"
#include "validation.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using k03::Candidate;
using k03::CandidateList;
using k03::LoadOptions;
using k03::RawRecord;

std::string number(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

std::string scoreOrNa(bool available, double value) {
    if (!available) {
        return "NA";
    }
    return number(value);
}

void printVector(const std::string& label, const Candidate& candidate) {
    std::cout << label << '|' << candidate.id << '|'
              << k03::statusToString(candidate.status) << '|'
              << scoreOrNa(candidate.m1Calculated, candidate.m1) << '|'
              << scoreOrNa(candidate.m2Calculated, candidate.m2) << '|'
              << scoreOrNa(candidate.scored, candidate.skorAkhir) << '\n';
}

Candidate makeCandidate(const std::string& id, const std::string& jenis,
                        const std::string& kontaminasi,
                        const std::string& karakteristik,
                        const std::string& bahaya,
                        const std::string& potensi,
                        const std::string& volume) {
    RawRecord raw;
    raw.id = id;
    raw.jenisSampah = jenis;
    raw.kontaminasi = kontaminasi;
    raw.karakteristikMaterial = karakteristik;
    raw.bahaya = bahaya;
    raw.potensiDaurUlang = potensi;
    raw.volume = volume;
    return k03::classifyRecord(raw).candidate;
}

bool loadDataset(CandidateList& list) {
    LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 30;
    const k03::LoadResult result =
        k03::loadCsv("data/dataset_synthetic.csv", list, options);
    if (!result.ok) {
        std::cerr << "LOAD_FAILED|" << result.errorLine << '|' << result.error
                  << '\n';
        return false;
    }
    return true;
}

}  // namespace

int main() {
    CandidateList dataset;
    if (!loadDataset(dataset)) {
        return 1;
    }
    k03::calculateAllScores(dataset);

    const char* ids[] = {"K03-001", "K03-002", "K03-003", "K03-004"};
    const char* labels[] = {"P01", "P02", "P03", "P04"};
    for (int index = 0; index < 4; ++index) {
        const k03::Node* node = dataset.findNodeById(ids[index]);
        if (node == nullptr) {
            std::cerr << "MISSING|" << ids[index] << '\n';
            return 1;
        }
        printVector(labels[index], node->data);
    }

    CandidateList single;
    std::string error;
    const Candidate sameRange = makeCandidate(
        "P-005", "ORGANIK", "20", "MUDAH_TERURAI", "2", "50", "10");
    single.append(sameRange, error);
    k03::calculateAllScores(single);
    printVector("P05", single.head()->data);

    CandidateList invalid;
    const Candidate invalidBahaya = makeCandidate(
        "P-006", "ORGANIK", "20", "MUDAH_TERURAI", "5", "50", "10");
    invalid.append(invalidBahaya, error);
    k03::calculateAllScores(invalid);
    printVector("P06", invalid.head()->data);

    CandidateList incomplete;
    const Candidate incompleteKontaminasi = makeCandidate(
        "P-007", "ORGANIK", "", "MUDAH_TERURAI", "2", "50", "10");
    incomplete.append(incompleteKontaminasi, error);
    k03::calculateAllScores(incomplete);
    printVector("P07", incomplete.head()->data);

    CandidateList unknown;
    const Candidate unknownJenis = makeCandidate(
        "P-008", "SAMPAH_CAMPUR", "20", "MUDAH_TERURAI", "2", "50", "10");
    unknown.append(unknownJenis, error);
    k03::calculateAllScores(unknown);
    printVector("P08", unknown.head()->data);

    Candidate duplicate;
    duplicate.id = "K03-001";
    duplicate.status = k03::RecordStatus::VALID;
    const bool duplicateAccepted = dataset.append(duplicate, error);
    std::cout << "P09|DUPLICATE|"
              << (duplicateAccepted ? "ACCEPTED" : "REJECTED") << '\n';

    const k03::Node* firstOrganik =
        k03::linearSearchByJenis(dataset, "ORGANIK");
    std::cout << "P10|SEARCH_ORGANIK|"
              << (firstOrganik == nullptr ? "NOT_FOUND" : firstOrganik->data.id)
              << '\n';

    CandidateList ranked;
    if (!loadDataset(ranked)) {
        return 1;
    }
    k03::calculateAllScores(ranked);
    k03::selectionSortByPriority(ranked);
    const k03::Node* last = ranked.head();
    while (last != nullptr && last->next != nullptr) {
        last = last->next;
    }
    std::cout << "P11|RANKING|" << ranked.head()->data.id << '|'
              << (last == nullptr ? "NONE" : last->data.id) << '\n';

    return 0;
}
