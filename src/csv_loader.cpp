#include "csv_loader.hpp"

#include "validation.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace k03 {
namespace {

bool parseCsvLine(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string field;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                field.push_back(ch);
            }
        } else if (ch == '"') {
            inQuotes = true;
        } else if (ch == ',') {
            fields.push_back(field);
            field.clear();
        } else {
            field.push_back(ch);
        }
    }
    if (inQuotes) {
        return false;
    }
    fields.push_back(field);
    return true;
}

bool parseUnsignedStrict(const std::string& value, unsigned long& out) {
    if (value.empty() || value[0] == '-') {
        return false;
    }
    try {
        std::size_t pos = 0;
        const unsigned long parsed = std::stoul(value, &pos);
        if (pos != value.size()) {
            return false;
        }
        out = parsed;
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    } catch (const std::out_of_range&) {
        return false;
    }
}

std::string lineError(std::size_t lineNumber, const std::string& message) {
    return "baris " + std::to_string(lineNumber) + ": " + message;
}

}  // namespace

LoadResult loadCsv(const std::string& path, CandidateList& target,
                   const LoadOptions& options) {
    LoadResult result;
    std::ifstream input(path);
    if (!input) {
        result.error = "tidak dapat membuka file: " + path;
        return result;
    }

    std::string line;
    std::size_t lineNumber = 0;
    if (!std::getline(input, line)) {
        result.error = "file kosong: " + path;
        return result;
    }
    ++lineNumber;

    std::vector<std::string> header;
    if (!parseCsvLine(line, header)) {
        result.errorLine = lineNumber;
        result.error = lineError(lineNumber, "format header CSV tidak valid");
        return result;
    }
    for (std::string& field : header) {
        field = trimCopy(field);
    }
    const std::vector<std::string> expectedHeader = {
        "id",
        "jenis_sampah",
        "kontaminasi_persen",
        "karakteristik_material",
        "tingkat_bahaya",
        "potensi_daur_ulang_persen",
        "volume_kg_per_hari",
        "data_origin",
        "seed"};
    if (header != expectedHeader) {
        result.errorLine = lineNumber;
        result.error = lineError(lineNumber, "header CSV tidak sesuai");
        return result;
    }

    CandidateList temporary;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (trimCopy(line).empty()) {
            continue;
        }

        std::vector<std::string> fields;
        if (!parseCsvLine(line, fields)) {
            result.errorLine = lineNumber;
            result.error = lineError(lineNumber, "format CSV tidak valid");
            return result;
        }
        if (fields.size() != 9) {
            result.errorLine = lineNumber;
            result.error = lineError(
                lineNumber, "jumlah field " + std::to_string(fields.size()) +
                                ", seharusnya 9");
            return result;
        }
        for (std::string& field : fields) {
            field = trimCopy(field);
        }

        const RawRecord raw{fields[0], fields[1], fields[2], fields[3],
                            fields[4], fields[5], fields[6]};

        if (fields[7] != "SYNTHETIC") {
            result.errorLine = lineNumber;
            result.error = lineError(lineNumber,
                                     "data_origin harus SYNTHETIC");
            return result;
        }
        unsigned long seed = 0;
        if (!parseUnsignedStrict(fields[8], seed)) {
            result.errorLine = lineNumber;
            result.error = lineError(lineNumber, "seed tidak valid");
            return result;
        }

        const ValidationResult validation = classifyRecord(raw);
        if (!validation.storable || validation.hasParseFailure) {
            result.errorLine = lineNumber;
            result.error = lineError(
                lineNumber, "record tidak dapat disimpan: " +
                                validation.candidate.statusReason);
            return result;
        }
        if (options.requireAllValid &&
            validation.candidate.status != RecordStatus::VALID) {
            result.errorLine = lineNumber;
            result.error = lineError(
                lineNumber,
                std::string("status ") +
                    statusToString(validation.candidate.status) + ": " +
                    validation.candidate.statusReason);
            return result;
        }

        std::string appendError;
        if (!temporary.append(validation.candidate, appendError)) {
            result.errorLine = lineNumber;
            result.error = lineError(lineNumber, appendError);
            return result;
        }
    }

    if (temporary.empty()) {
        result.error = "tidak ada record data pada file: " + path;
        return result;
    }
    if (options.expectedCount != 0 &&
        temporary.count() != options.expectedCount) {
        result.error = "jumlah record " + std::to_string(temporary.count()) +
                       ", seharusnya " +
                       std::to_string(options.expectedCount);
        return result;
    }

    target = std::move(temporary);
    result.ok = true;
    result.recordsLoaded = target.count();
    return result;
}

}  // namespace k03
