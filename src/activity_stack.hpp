#pragma once

#include "model.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace k03 {

enum class ActivityKind {
    ADD,
    UPDATE,
    DELETE,
    LOAD,
    SAVE
};

const char* activityKindToString(ActivityKind kind);

struct Activity {
    ActivityKind kind = ActivityKind::SAVE;
    std::string aksi;
    std::string detail;
    std::optional<Candidate> before;
    std::optional<Candidate> after;
    std::optional<std::vector<Candidate>> beforeAll;
};

class ActivityStack {
public:
    static constexpr std::size_t kCapacity = 100;

    ActivityStack() = default;
    ActivityStack(const ActivityStack&) = delete;
    ActivityStack& operator=(const ActivityStack&) = delete;

    bool push(const Activity& activity);
    bool pop(Activity& out);
    const Activity* peek() const;
    const Activity* fromTop(std::size_t offset) const;

    bool isEmpty() const;
    bool isFull() const;
    std::size_t size() const;
    std::size_t capacity() const;
    void clear();

private:
    Activity items_[kCapacity]{};
    std::size_t top_ = 0;
};

}  // namespace k03
