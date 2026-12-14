#pragma once

#include "model.hpp"

#include <string>

namespace k03 {

struct RawRecord {
    std::string id;
    std::string jenisSampah;
    std::string kontaminasi;
    std::string karakteristikMaterial;
    std::string bahaya;
    std::string potensiDaurUlang;
    std::string volume;
};

struct ValidationResult {
    Candidate candidate;
    bool storable = true;
    bool hasParseFailure = false;
};

std::string trimCopy(const std::string& value);
bool isMissingToken(const std::string& value);
ValidationResult classifyRecord(const RawRecord& raw);

}  // namespace k03
