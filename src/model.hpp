#pragma once

#include <optional>
#include <string>

namespace k03 {

enum class RecordStatus {
    VALID,
    DATA_INCOMPLETE,
    INVALID
};

const char* statusToString(RecordStatus status);
bool isJenisValid(const std::string& value);
bool isKarakteristikValid(const std::string& value);

struct Candidate {
    std::string id;
    std::string jenisSampah;
    std::optional<double> kontaminasiPersen;
    std::string karakteristikMaterial;
    std::optional<int> tingkatBahaya;
    std::optional<double> potensiDaurUlangPersen;
    std::optional<double> volumeKgPerHari;
    RecordStatus status = RecordStatus::INVALID;
    std::string statusReason;

    double skorJenis = 0.0;
    double skorKontaminasi = 0.0;
    double skorKarakteristik = 0.0;
    bool m1Calculated = false;
    double skorBahaya = 0.0;
    double skorDaurUlang = 0.0;
    double skorVolume = 0.0;
    bool m2Calculated = false;
    double m1 = 0.0;
    double m2 = 0.0;
    double skorAkhir = 0.0;
    bool scored = false;
};

}  // namespace k03
