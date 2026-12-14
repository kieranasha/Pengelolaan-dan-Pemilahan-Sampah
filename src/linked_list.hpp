#pragma once

#include "model.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace k03 {

struct Node {
    Candidate data;
    Node* next = nullptr;
};

class CandidateList {
public:
    CandidateList() = default;
    ~CandidateList();

    CandidateList(const CandidateList&) = delete;
    CandidateList& operator=(const CandidateList&) = delete;

    CandidateList(CandidateList&& other) noexcept;
    CandidateList& operator=(CandidateList&& other) noexcept;

    bool empty() const;
    std::size_t count() const;

    Node* head();
    const Node* head() const;

    Node* findNodeById(const std::string& id);
    const Node* findNodeById(const std::string& id) const;
    bool containsId(const std::string& id) const;

    bool append(const Candidate& candidate, std::string& error);
    bool updateById(const std::string& id, const Candidate& updated,
                    std::string& error);
    bool deleteById(const std::string& id);

    void clear();
    void swap(CandidateList& other) noexcept;
    std::vector<Candidate> toVector() const;

private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t count_ = 0;
};

}  // namespace k03
