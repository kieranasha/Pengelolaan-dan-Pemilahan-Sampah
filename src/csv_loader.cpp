#include "csv_loader.hpp"

#include "validation.hpp"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace k03 {
namespace {

struct CsvRecord {
    std::vector<std::string> fields;
    std::size_t line = 0;
};

bool parseCsvContent(const std::string& content,
                     std::vector<CsvRecord>& records, std::size_t& errorLine,
                     std::string& error) {
    records.clear();
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;
    bool started = false;
    std::size_t line = 1;
    std::size_t recordLine = 1;

    const auto finishRecord = [&]() {
        fields.push_back(field);
        field.clear();
        const bool blank = fields.size() == 1 && trimCopy(fields[0]).empty();
        if (!blank) {
            records.push_back(CsvRecord{fields, recordLine});
        }
        fields.clear();
        started = false;
    };

    for (std::size_t i = 0; i < content.size(); ++i) {
        const char ch = content[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < content.size() && content[i + 1] == '"') {
                    field.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else if (ch == '\r' || ch == '\n') {
                if (ch == '\r' && i + 1 < content.size() &&
                    content[i + 1] == '\n') {
                    ++i;
                }
                field.push_back('\n');
                ++line;
            } else {
                field.push_back(ch);
            }
        } else if (ch == '"') {
            if (!started) {
                started = true;
                recordLine = line;
            }
            inQuotes = true;
        } else if (ch == ',') {
            if (!started) {
                started = true;
                recordLine = line;
            }
            fields.push_back(field);
            field.clear();
        } else if (ch == '\r' || ch == '\n') {
            if (ch == '\r' && i + 1 < content.size() &&
                content[i + 1] == '\n') {
                ++i;
            }
            if (started || !field.empty() || !fields.empty()) {
                finishRecord();
            }
            ++line;
        } else {
            if (!started) {
                started = true;
                recordLine = line;
            }
            field.push_back(ch);
        }
    }

    if (inQuotes) {
        errorLine = recordLine;
        error = "format CSV tidak valid: tanda kutip tidak ditutup";
        return false;
    }
    if (started || !field.empty() || !fields.empty()) {
        finishRecord();
    }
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

std::string escapeCsvField(const std::string& value) {
    const std::size_t special = value.find_first_of(",\"\r\n");
    if (special == std::string::npos) {
        return value;
    }
    std::string escaped;
    escaped.reserve(value.size() + 2);
    escaped.push_back('"');
    for (char ch : value) {
        if (ch == '"') {
            escaped.push_back('"');
        }
        escaped.push_back(ch);
    }
    escaped.push_back('"');
    return escaped;
}

std::string formatRawDouble(double value) {
    std::ostringstream out;
    out << std::setprecision(std::numeric_limits<double>::max_digits10)
        << value;
    return out.str();
}

std::string formatRawDouble(const std::optional<double>& value) {
    return value.has_value() ? formatRawDouble(*value) : std::string{};
}

std::string formatRawInt(const std::optional<int>& value) {
    return value.has_value() ? std::to_string(*value) : std::string{};
}

std::string joinRow(const std::vector<std::string>& fields) {
    std::string row;
    for (const std::string& field : fields) {
        if (!row.empty()) {
            row.push_back(',');
        }
        row += escapeCsvField(field);
    }
    row.push_back('\n');
    return row;
}

}  // namespace

LoadResult loadCsv(const std::string& path, CandidateList& target,
                   const LoadOptions& options) {
    LoadResult result;
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        result.error = "tidak dapat membuka file: " + path;
        return result;
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();
    if (input.bad()) {
        result.error = "gagal membaca file: " + path;
        return result;
    }
    const std::string content = buffer.str();
    if (content.empty()) {
        result.error = "file kosong: " + path;
        return result;
    }

    std::vector<CsvRecord> records;
    std::size_t parseLine = 0;
    std::string parseError;
    if (!parseCsvContent(content, records, parseLine, parseError)) {
        result.errorLine = parseLine;
        result.error = lineError(parseLine, parseError);
        return result;
    }
    if (records.empty()) {
        result.error = "file kosong: " + path;
        return result;
    }

    std::vector<std::string> header = records.front().fields;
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
        result.errorLine = records.front().line;
        result.error = lineError(records.front().line,
                                 "header CSV tidak sesuai");
        return result;
    }

    CandidateList temporary;
    for (std::size_t i = 1; i < records.size(); ++i) {
        const std::size_t lineNumber = records[i].line;
        const std::vector<std::string> rawFields = records[i].fields;
        if (rawFields.size() != 9) {
            result.errorLine = lineNumber;
            result.error = lineError(
                lineNumber, "jumlah field " + std::to_string(rawFields.size()) +
                                ", seharusnya 9");
            return result;
        }

        std::vector<std::string> fields = rawFields;
        for (std::string& field : fields) {
            field = trimCopy(field);
        }

        const RawRecord raw{fields[0], fields[1], fields[2], fields[3],
                            fields[4], fields[5], fields[6]};

        if (fields[7] != "SYNTHETIC") {
            result.errorLine = lineNumber;
            result.error =
                lineError(lineNumber, "data_origin harus SYNTHETIC");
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

SaveResult saveCsv(const std::string& path, const CandidateList& source) {
    SaveResult result;
    if (path.empty()) {
        result.error = "path file tujuan kosong";
        return result;
    }
    if (source.empty()) {
        result.error = "tidak ada data untuk disimpan";
        return result;
    }

    std::size_t nonValid = 0;
    std::string firstProblem;
    for (const Node* current = source.head(); current != nullptr;
         current = current->next) {
        if (current->data.status != RecordStatus::VALID) {
            if (nonValid == 0) {
                firstProblem = "ID " + current->data.id + " status " +
                               statusToString(current->data.status);
                if (!current->data.statusReason.empty()) {
                    firstProblem += ": " + current->data.statusReason;
                }
            }
            ++nonValid;
        }
    }
    if (nonValid > 0) {
        result.error = "tidak dapat menyimpan: " + std::to_string(nonValid) +
                       " record bukan VALID (pertama " + firstProblem + ")";
        return result;
    }

    const std::string temporaryPath = path + ".tmp";
    std::ofstream output(temporaryPath,
                         std::ios::out | std::ios::trunc | std::ios::binary);
    if (!output) {
        result.error = "tidak dapat membuka file tulis: " + temporaryPath;
        return result;
    }

    output << "id,jenis_sampah,kontaminasi_persen,karakteristik_material,"
              "tingkat_bahaya,potensi_daur_ulang_persen,volume_kg_per_hari,"
              "data_origin,seed\n";

    std::size_t written = 0;
    for (const Node* current = source.head(); current != nullptr;
         current = current->next) {
        const Candidate& candidate = current->data;
        const std::vector<std::string> fields = {
            candidate.id,
            candidate.jenisSampah,
            formatRawDouble(candidate.kontaminasiPersen),
            candidate.karakteristikMaterial,
            formatRawInt(candidate.tingkatBahaya),
            formatRawDouble(candidate.potensiDaurUlangPersen),
            formatRawDouble(candidate.volumeKgPerHari),
            "SYNTHETIC",
            "42"};
        output << joinRow(fields);
        if (!output) {
            output.close();
            std::remove(temporaryPath.c_str());
            result.error = "gagal menulis file: " + temporaryPath;
            return result;
        }
        ++written;
    }

    output.flush();
    if (!output) {
        output.close();
        std::remove(temporaryPath.c_str());
        result.error = "gagal menulis file: " + temporaryPath;
        return result;
    }
    output.close();
    if (output.fail()) {
        std::remove(temporaryPath.c_str());
        result.error = "gagal menutup file: " + temporaryPath;
        return result;
    }
    if (std::rename(temporaryPath.c_str(), path.c_str()) != 0) {
        std::remove(temporaryPath.c_str());
        result.error = "gagal mengganti file tujuan: " + path;
        return result;
    }

    result.ok = true;
    result.recordsWritten = written;
    return result;
}

}  // namespace k03
