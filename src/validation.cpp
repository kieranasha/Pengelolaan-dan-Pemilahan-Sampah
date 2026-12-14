#include "validation.hpp"

#include <cctype>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace k03 {
namespace {

std::string upperCopy(const std::string& value) {
    std::string result;
    result.reserve(value.size());
    for (char ch : value) {
        result.push_back(static_cast<char>(
            std::toupper(static_cast<unsigned char>(ch))));
    }
    return result;
}

bool parseDoubleStrict(const std::string& value, double& out) {
    try {
        std::size_t pos = 0;
        const double parsed = std::stod(value, &pos);
        if (pos != value.size() || !std::isfinite(parsed)) {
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

bool parseIntStrict(const std::string& value, int& out) {
    try {
        std::size_t pos = 0;
        const int parsed = std::stoi(value, &pos);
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

std::string joinReasons(const std::vector<std::string>& reasons) {
    std::string result;
    for (const std::string& reason : reasons) {
        if (!result.empty()) {
            result += "; ";
        }
        result += reason;
    }
    return result;
}

}  // namespace

std::string trimCopy(const std::string& value) {
    std::size_t begin = 0;
    while (begin < value.size() &&
           std::isspace(static_cast<unsigned char>(value[begin])) != 0) {
        ++begin;
    }
    std::size_t end = value.size();
    while (end > begin &&
           std::isspace(static_cast<unsigned char>(value[end - 1])) != 0) {
        --end;
    }
    return value.substr(begin, end - begin);
}

bool isMissingToken(const std::string& value) {
    const std::string normalized = upperCopy(trimCopy(value));
    return normalized.empty() || normalized == "NA" || normalized == "N/A" ||
           normalized == "NULL" || normalized == "NIL" ||
           normalized == "TIDAK DIKETAHUI" ||
           normalized == "TIDAK_DIKETAHUI" || normalized == "UNKNOWN";
}

ValidationResult classifyRecord(const RawRecord& raw) {
    ValidationResult result;
    Candidate& candidate = result.candidate;
    std::vector<std::string> invalidReasons;
    std::vector<std::string> missingReasons;

    const std::string idText = trimCopy(raw.id);
    if (isMissingToken(idText)) {
        candidate.id.clear();
        missingReasons.push_back("id kosong");
        result.storable = false;
    } else {
        candidate.id = idText;
    }

    const std::string jenisText = trimCopy(raw.jenisSampah);
    if (isMissingToken(jenisText)) {
        candidate.jenisSampah.clear();
        missingReasons.push_back("jenis_sampah kosong");
    } else {
        candidate.jenisSampah = jenisText;
        if (!isJenisValid(candidate.jenisSampah)) {
            invalidReasons.push_back("jenis_sampah tidak dikenal");
        }
    }

    const auto processDouble = [&](const std::string& rawValue,
                                   std::optional<double>& field,
                                   const char* name, double minimum,
                                   double maximum) {
        const std::string text = trimCopy(rawValue);
        if (isMissingToken(text)) {
            field.reset();
            missingReasons.push_back(std::string(name) + " kosong");
            return;
        }
        double parsed = 0.0;
        if (!parseDoubleStrict(text, parsed)) {
            field.reset();
            invalidReasons.push_back(std::string(name) +
                                     " tidak dapat diparse");
            result.hasParseFailure = true;
            result.storable = false;
            return;
        }
        field = parsed;
        if (parsed < minimum || parsed > maximum) {
            invalidReasons.push_back(std::string(name) +
                                     " di luar rentang");
        }
    };

    processDouble(raw.kontaminasi, candidate.kontaminasiPersen,
                  "kontaminasi_persen", 0.0, 100.0);

    const std::string karakteristikText =
        trimCopy(raw.karakteristikMaterial);
    if (isMissingToken(karakteristikText)) {
        candidate.karakteristikMaterial.clear();
        missingReasons.push_back("karakteristik_material kosong");
    } else {
        candidate.karakteristikMaterial = karakteristikText;
        if (!isKarakteristikValid(candidate.karakteristikMaterial)) {
            invalidReasons.push_back("karakteristik_material tidak dikenal");
        }
    }

    const std::string bahayaText = trimCopy(raw.bahaya);
    if (isMissingToken(bahayaText)) {
        candidate.tingkatBahaya.reset();
        missingReasons.push_back("tingkat_bahaya kosong");
    } else {
        int parsed = 0;
        if (!parseIntStrict(bahayaText, parsed)) {
            candidate.tingkatBahaya.reset();
            invalidReasons.push_back("tingkat_bahaya tidak dapat diparse");
            result.hasParseFailure = true;
            result.storable = false;
        } else {
            candidate.tingkatBahaya = parsed;
            if (parsed < 0 || parsed > 4) {
                invalidReasons.push_back("tingkat_bahaya di luar rentang");
            }
        }
    }

    processDouble(raw.potensiDaurUlang, candidate.potensiDaurUlangPersen,
                  "potensi_daur_ulang_persen", 0.0, 100.0);
    processDouble(raw.volume, candidate.volumeKgPerHari,
                  "volume_kg_per_hari", 1.0, 500.0);

    std::vector<std::string> allReasons = invalidReasons;
    allReasons.insert(allReasons.end(), missingReasons.begin(),
                      missingReasons.end());

    if (!invalidReasons.empty()) {
        candidate.status = RecordStatus::INVALID;
    } else if (!missingReasons.empty()) {
        candidate.status = RecordStatus::DATA_INCOMPLETE;
    } else {
        candidate.status = RecordStatus::VALID;
    }
    candidate.statusReason = joinReasons(allReasons);

    return result;
}

}  // namespace k03
