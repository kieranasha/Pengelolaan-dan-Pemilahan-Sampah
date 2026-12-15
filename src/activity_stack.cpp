#include "activity_stack.hpp"

namespace k03 {

const char* activityKindToString(ActivityKind kind) {
    switch (kind) {
        case ActivityKind::ADD:
            return "TAMBAH";
        case ActivityKind::UPDATE:
            return "UBAH";
        case ActivityKind::DELETE:
            return "HAPUS";
        case ActivityKind::LOAD:
            return "MUAT";
        case ActivityKind::SAVE:
            return "SIMPAN";
    }
    return "TIDAK_DIKENAL";
}

bool ActivityStack::push(const Activity& activity) {
    if (isFull()) {
        return false;
    }
    items_[top_] = activity;
    ++top_;
    return true;
}

bool ActivityStack::pop(Activity& out) {
    if (isEmpty()) {
        return false;
    }
    --top_;
    out = items_[top_];
    items_[top_] = Activity{};
    return true;
}

const Activity* ActivityStack::peek() const {
    if (isEmpty()) {
        return nullptr;
    }
    return &items_[top_ - 1];
}

const Activity* ActivityStack::fromTop(std::size_t offset) const {
    if (offset >= top_) {
        return nullptr;
    }
    return &items_[top_ - 1 - offset];
}

bool ActivityStack::isEmpty() const {
    return top_ == 0;
}

bool ActivityStack::isFull() const {
    return top_ == kCapacity;
}

std::size_t ActivityStack::size() const {
    return top_;
}

std::size_t ActivityStack::capacity() const {
    return kCapacity;
}

void ActivityStack::clear() {
    for (std::size_t i = 0; i < top_; ++i) {
        items_[i] = Activity{};
    }
    top_ = 0;
}

}  // namespace k03
