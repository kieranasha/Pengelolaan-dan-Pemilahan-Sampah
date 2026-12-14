#include "ranking.hpp"

#include "algorithms.hpp"
#include "scoring.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>

namespace k03 {
namespace {

std::string indent(int depth) {
    return std::string(static_cast<std::size_t>(depth) * 2, ' ');
}

void traceEnter(const char* name, int depth, bool trace, std::ostream& out) {
    if (trace) {
        out << "[CALL] " << indent(depth) << name << '\n';
    }
}

void traceReturn(const char* name, int depth, bool trace, std::ostream& out) {
    if (trace) {
        out << "[RETURN] " << indent(depth) << name << '\n';
    }
}

std::string formatScore(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

std::size_t countRanked(const CandidateList& list) {
    std::size_t rankedCount = 0;
    const Node* current = list.head();
    while (current != nullptr) {
        if (hasFinalScore(current->data)) {
            ++rankedCount;
        }
        current = current->next;
    }
    return rankedCount;
}

}  // namespace

std::size_t buildRanking(CandidateList& list, std::ostream& out, bool trace,
                         int traceDepth) {
    traceEnter("buildRanking", traceDepth, trace, out);
    const std::size_t rankedCount = countRanked(list);
    selectionSortByPriority(list, trace ? &out : nullptr, traceDepth + 1);
    traceReturn("buildRanking", traceDepth, trace, out);
    return rankedCount;
}

void showRanking(CandidateList& list, std::ostream& out, bool trace,
                 int traceDepth) {
    traceEnter("showRanking", traceDepth, trace, out);
    const std::size_t rankedCount =
        buildRanking(list, out, trace, traceDepth + 1);

    if (rankedCount == 0) {
        out << "Tidak ada record VALID dengan skor akhir untuk ranking.\n";
    } else {
        out << "Ranking final (S = 0.50*M1 + 0.50*M2; " << rankedCount
            << " record VALID):\n";
        std::size_t rank = 1;
        const Node* current = list.head();
        while (current != nullptr) {
            if (hasFinalScore(current->data)) {
                out << rank << ". " << current->data.id
                    << " | S=" << formatScore(current->data.skorAkhir)
                    << " | M1=" << formatScore(current->data.m1)
                    << " | M2=" << formatScore(current->data.m2) << '\n';
                ++rank;
            }
            current = current->next;
        }
    }

    bool printedExclusionHeader = false;
    const Node* current = list.head();
    while (current != nullptr) {
        const Candidate& candidate = current->data;
        const bool excluded =
            candidate.status != RecordStatus::VALID || !candidate.scored;
        if (excluded) {
            if (!printedExclusionHeader) {
                out << "\nRecord tidak masuk ranking:\n";
                printedExclusionHeader = true;
            }
            out << "- " << candidate.id << ": "
                << statusToString(candidate.status);
            if (!candidate.statusReason.empty()) {
                out << " - " << candidate.statusReason;
            } else if (candidate.status == RecordStatus::VALID) {
                out << " - skor akhir belum tersedia";
            } else {
                out << " - alasan tidak tersedia";
            }
            out << " (tidak masuk ranking)\n";
        }
        current = current->next;
    }

    traceReturn("showRanking", traceDepth, trace, out);
}

}  // namespace k03
