#include "linked_list.hpp"

#include <new>
#include <utility>

namespace k03 {

CandidateList::~CandidateList() {
    clear();
}

CandidateList::CandidateList(CandidateList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), count_(other.count_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.count_ = 0;
}

CandidateList& CandidateList::operator=(CandidateList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        count_ = other.count_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.count_ = 0;
    }
    return *this;
}

bool CandidateList::empty() const {
    return count_ == 0;
}

std::size_t CandidateList::count() const {
    return count_;
}

Node* CandidateList::head() {
    return head_;
}

const Node* CandidateList::head() const {
    return head_;
}

Node* CandidateList::findNodeById(const std::string& id) {
    Node* current = head_;
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

const Node* CandidateList::findNodeById(const std::string& id) const {
    const Node* current = head_;
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool CandidateList::containsId(const std::string& id) const {
    return findNodeById(id) != nullptr;
}

bool CandidateList::append(const Candidate& candidate, std::string& error) {
    if (candidate.id.empty()) {
        error = "ID tidak boleh kosong";
        return false;
    }
    if (containsId(candidate.id)) {
        error = "ID duplikat: " + candidate.id;
        return false;
    }

    Node* node = nullptr;
    try {
        node = new Node;
    } catch (const std::bad_alloc&) {
        error = "alokasi memori gagal";
        return false;
    }
    node->data = candidate;

    if (tail_ == nullptr) {
        head_ = node;
        tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++count_;
    return true;
}

bool CandidateList::updateById(const std::string& id,
                               const Candidate& updated, std::string& error) {
    if (updated.id.empty()) {
        error = "ID tidak boleh kosong";
        return false;
    }
    Node* target = findNodeById(id);
    if (target == nullptr) {
        error = "ID tidak ditemukan: " + id;
        return false;
    }
    if (updated.id != id && containsId(updated.id)) {
        error = "ID duplikat: " + updated.id;
        return false;
    }
    target->data = updated;
    return true;
}

bool CandidateList::deleteById(const std::string& id) {
    Node* previous = nullptr;
    Node* current = head_;
    while (current != nullptr && current->data.id != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        head_ = current->next;
    } else {
        previous->next = current->next;
    }
    if (current == tail_) {
        tail_ = previous;
    }
    delete current;
    --count_;
    if (count_ == 0) {
        head_ = nullptr;
        tail_ = nullptr;
    }
    return true;
}

void CandidateList::clear() {
    Node* current = head_;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head_ = nullptr;
    tail_ = nullptr;
    count_ = 0;
}

void CandidateList::swap(CandidateList& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(count_, other.count_);
}

std::vector<Candidate> CandidateList::toVector() const {
    std::vector<Candidate> result;
    result.reserve(count_);
    const Node* current = head_;
    while (current != nullptr) {
        result.push_back(current->data);
        current = current->next;
    }
    return result;
}

}  // namespace k03
