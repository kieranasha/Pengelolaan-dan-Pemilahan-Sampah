#include "algorithms.hpp"

#include <ostream>
#include <string>

namespace k03 {
namespace {

std::string indent(int depth) {
    return std::string(static_cast<std::size_t>(depth) * 2, ' ');
}

void traceEnter(const char* name, int depth, std::ostream* traceOut) {
    if (traceOut != nullptr) {
        *traceOut << "[CALL] " << indent(depth) << name << '\n';
    }
}

void traceReturn(const char* name, int depth, std::ostream* traceOut) {
    if (traceOut != nullptr) {
        *traceOut << "[RETURN] " << indent(depth) << name << '\n';
    }
}

}  // namespace

bool priorityComesBefore(const Candidate& left, const Candidate& right) {
    const bool leftValid = left.status == RecordStatus::VALID;
    const bool rightValid = right.status == RecordStatus::VALID;
    if (leftValid != rightValid) {
        return leftValid;
    }
    if (left.skorAkhir != right.skorAkhir) {
        return left.skorAkhir > right.skorAkhir;
    }
    if (left.m1 != right.m1) {
        return left.m1 > right.m1;
    }
    return left.id < right.id;
}

void selectionSortByPriority(CandidateList& list, std::ostream* traceOut,
                             int traceDepth) {
    traceEnter("selectionSortByPriority", traceDepth, traceOut);
    for (Node* selected = list.head(); selected != nullptr;
         selected = selected->next) {
        Node* best = selected;
        for (Node* candidate = selected->next; candidate != nullptr;
             candidate = candidate->next) {
            if (priorityComesBefore(candidate->data, best->data)) {
                best = candidate;
            }
        }
        if (best != selected) {
            Candidate temporary = selected->data;
            selected->data = best->data;
            best->data = temporary;
        }
    }
    traceReturn("selectionSortByPriority", traceDepth, traceOut);
}

Node* linearSearchById(CandidateList& list, const std::string& id) {
    Node* current = list.head();
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

const Node* linearSearchById(const CandidateList& list,
                             const std::string& id) {
    const Node* current = list.head();
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

Node* linearSearchByJenis(CandidateList& list,
                          const std::string& jenisSampah) {
    Node* current = list.head();
    while (current != nullptr) {
        if (current->data.jenisSampah == jenisSampah) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

const Node* linearSearchByJenis(const CandidateList& list,
                                const std::string& jenisSampah) {
    const Node* current = list.head();
    while (current != nullptr) {
        if (current->data.jenisSampah == jenisSampah) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

}  // namespace k03
