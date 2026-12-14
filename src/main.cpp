#include "algorithms.hpp"
#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "m1.hpp"
#include "m2.hpp"
#include "model.hpp"
#include "ranking.hpp"
#include "scoring.hpp"
#include "validation.hpp"

#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

using k03::Candidate;
using k03::CandidateList;
using k03::LoadOptions;
using k03::LoadResult;
using k03::Node;
using k03::RawRecord;
using k03::RecordStatus;
using k03::ValidationResult;

std::string formatNumber(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

std::string formatDouble(const std::optional<double>& value) {
    if (!value.has_value()) {
        return "NA";
    }
    return formatNumber(*value);
}

std::string formatInt(const std::optional<int>& value) {
    if (!value.has_value()) {
        return "NA";
    }
    return std::to_string(*value);
}

void printCandidate(const Candidate& candidate) {
    std::cout << "ID                    : " << candidate.id << '\n';
    std::cout << "Jenis sampah          : "
              << (candidate.jenisSampah.empty() ? "NA"
                                                : candidate.jenisSampah)
              << '\n';
    std::cout << "Kontaminasi (%)       : "
              << formatDouble(candidate.kontaminasiPersen) << '\n';
    std::cout << "Karakteristik material: "
              << (candidate.karakteristikMaterial.empty()
                      ? "NA"
                      : candidate.karakteristikMaterial)
              << '\n';
    std::cout << "Tingkat bahaya        : "
              << formatInt(candidate.tingkatBahaya) << '\n';
    std::cout << "Potensi daur ulang (%) : "
              << formatDouble(candidate.potensiDaurUlangPersen) << '\n';
    std::cout << "Volume (kg/hari)      : "
              << formatDouble(candidate.volumeKgPerHari) << '\n';
    std::cout << "Status                : "
              << k03::statusToString(candidate.status) << '\n';
    if (!candidate.statusReason.empty()) {
        std::cout << "Alasan status         : " << candidate.statusReason
                  << '\n';
    }
    if (candidate.m1Calculated) {
        std::cout << "Skor jenis (M1)       : "
                  << formatNumber(candidate.skorJenis) << '\n';
        std::cout << "Skor kontaminasi (M1) : "
                  << formatNumber(candidate.skorKontaminasi) << '\n';
        std::cout << "Skor karakteristik M1 : "
                  << formatNumber(candidate.skorKarakteristik) << '\n';
        std::cout << "M1                    : " << formatNumber(candidate.m1)
                  << '\n';
    }
    if (candidate.m2Calculated) {
        std::cout << "Skor bahaya (M2)      : "
                  << formatNumber(candidate.skorBahaya) << '\n';
        std::cout << "Skor daur ulang (M2)  : "
                  << formatNumber(candidate.skorDaurUlang) << '\n';
        std::cout << "Skor volume (M2)      : "
                  << formatNumber(candidate.skorVolume) << '\n';
        std::cout << "M2                    : " << formatNumber(candidate.m2)
                  << '\n';
    }
    std::cout << "Skor akhir (S)        : "
              << (candidate.scored ? formatNumber(candidate.skorAkhir) : "NA")
              << '\n';
}

void printList(const CandidateList& list) {
    if (list.empty()) {
        std::cout << "Daftar kosong.\n";
        return;
    }
    std::cout << "Jumlah record: " << list.count() << "\n\n";
    const Node* current = list.head();
    std::size_t number = 1;
    while (current != nullptr) {
        std::cout << "[" << number << "]\n";
        printCandidate(current->data);
        std::cout << '\n';
        current = current->next;
        ++number;
    }
}

void printPointerMap(const CandidateList& list) {
    if (list.empty()) {
        std::cout << "Daftar kosong.\n";
        return;
    }
    std::cout << "Peta pointer (debug): head="
              << static_cast<const void*>(list.head())
              << " count=" << list.count() << '\n';
    const Node* current = list.head();
    while (current != nullptr) {
        std::cout << "node=" << static_cast<const void*>(current)
                  << " next=" << static_cast<const void*>(current->next)
                  << " id=" << current->data.id << '\n';
        current = current->next;
    }
}

bool ask(const std::string& label, std::string& value) {
    std::cout << label;
    if (!std::getline(std::cin, value)) {
        std::cout << "\nInput berakhir.\n";
        return false;
    }
    value = k03::trimCopy(value);
    return true;
}

bool parseIntText(const std::string& text, int& value) {
    try {
        std::size_t pos = 0;
        const int parsed = std::stoi(text, &pos);
        if (pos != text.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    } catch (const std::out_of_range&) {
        return false;
    }
}

bool inputRawRecord(RawRecord& raw) {
    return ask("ID: ", raw.id) &&
           ask("Jenis sampah (ORGANIK/ANORGANIK_DAUR_ULANG/RESIDU/B3): ",
               raw.jenisSampah) &&
           ask("Kontaminasi persen (0-100, kosongkan jika tidak diketahui): ",
               raw.kontaminasi) &&
           ask("Karakteristik material "
               "(MUDAH_TERURAI/DAPAT_DIDAUR_ULANG/RESIDU/BERBAHAYA): ",
               raw.karakteristikMaterial) &&
           ask("Tingkat bahaya (0-4, kosongkan jika tidak diketahui): ",
               raw.bahaya) &&
           ask("Potensi daur ulang persen (0-100, kosongkan jika tidak "
               "diketahui): ",
               raw.potensiDaurUlang) &&
           ask("Volume kg per hari (1-500, kosongkan jika tidak diketahui): ",
               raw.volume);
}

void addRecord(CandidateList& list) {
    RawRecord raw;
    if (!inputRawRecord(raw)) {
        return;
    }
    const ValidationResult validation = k03::classifyRecord(raw);
    if (!validation.storable) {
        std::cout << "Ditolak: " << validation.candidate.statusReason << '\n';
        return;
    }
    std::string error;
    if (!list.append(validation.candidate, error)) {
        std::cout << "Gagal menambah record: " << error << '\n';
        return;
    }
    std::cout << "Record ditambahkan. Status: "
              << k03::statusToString(validation.candidate.status) << '\n';
}

void updateRecord(CandidateList& list) {
    std::string id;
    if (!ask("ID yang diubah: ", id)) {
        return;
    }
    const Node* current = list.findNodeById(id);
    if (current == nullptr) {
        std::cout << "ID tidak ditemukan: " << id << '\n';
        return;
    }
    std::cout << "Data saat ini:\n";
    printCandidate(current->data);

    RawRecord raw;
    if (!inputRawRecord(raw)) {
        return;
    }
    const ValidationResult validation = k03::classifyRecord(raw);
    if (!validation.storable) {
        std::cout << "Ditolak: " << validation.candidate.statusReason << '\n';
        return;
    }
    std::string error;
    if (!list.updateById(id, validation.candidate, error)) {
        std::cout << "Gagal mengubah record: " << error << '\n';
        return;
    }
    std::cout << "Record diperbarui. Status: "
              << k03::statusToString(validation.candidate.status) << '\n';
}

void deleteRecord(CandidateList& list) {
    std::string id;
    if (!ask("ID yang dihapus: ", id)) {
        return;
    }
    if (list.deleteById(id)) {
        std::cout << "Record dihapus: " << id << '\n';
    } else {
        std::cout << "ID tidak ditemukan: " << id << '\n';
    }
}

void findRecord(const CandidateList& list) {
    std::string id;
    if (!ask("ID yang dicari: ", id)) {
        return;
    }
    const Node* node = k03::linearSearchById(list, id);
    if (node == nullptr) {
        std::cout << "ID tidak ditemukan: " << id << '\n';
        return;
    }
    printCandidate(node->data);
}

void findRecordByJenis(const CandidateList& list) {
    std::string jenis;
    if (!ask("Jenis sampah yang dicari: ", jenis)) {
        return;
    }
    const Node* node = k03::linearSearchByJenis(list, jenis);
    if (node == nullptr) {
        std::cout << "Jenis sampah tidak ditemukan: " << jenis << '\n';
        return;
    }
    std::cout << "Record pertama dengan jenis " << jenis << ":\n";
    printCandidate(node->data);
}

void loadDataset(CandidateList& list) {
    LoadOptions options;
    options.requireAllValid = true;
    options.expectedCount = 30;
    const LoadResult result =
        k03::loadCsv("data/dataset_synthetic.csv", list, options);
    if (!result.ok) {
        std::cout << "Gagal memuat dataset";
        if (result.errorLine != 0) {
            std::cout << " pada baris " << result.errorLine;
        }
        std::cout << ": " << result.error << '\n';
        return;
    }
    std::cout << "Dataset dimuat: " << result.recordsLoaded << " record.\n";
}

void printScoringSummary(const k03::ScoringBatchResult& result) {
    std::cout << "Skor akhir (S) dihitung: " << result.finalCalculatedCount
              << " dari " << result.validCount << " record VALID.\n";
    std::cout << "M1 terhitung: " << result.m1.calculatedCount << "/"
              << result.m1.validCount << "; M2 terhitung: "
              << result.m2.calculatedCount << "/" << result.m2.validCount
              << ".\n";
    if (result.m1.rangeAvailable) {
        std::cout << "Rentang kontaminasi VALID: "
                  << formatNumber(result.m1.minimumKontaminasi) << " s.d. "
                  << formatNumber(result.m1.maximumKontaminasi) << " %\n";
    }
    if (result.m2.rangeAvailable) {
        std::cout << "Rentang potensi daur ulang VALID: "
                  << formatNumber(result.m2.minimumPotensiDaurUlang)
                  << " s.d. "
                  << formatNumber(result.m2.maximumPotensiDaurUlang)
                  << " %\n";
        std::cout << "Rentang volume VALID: "
                  << formatNumber(result.m2.minimumVolume) << " s.d. "
                  << formatNumber(result.m2.maximumVolume) << " kg/hari\n";
    }
    if (result.failedCount > 0) {
        std::cout << "Record gagal mendapat skor akhir: " << result.failedCount
                  << "; kesalahan pertama: " << result.firstError << '\n';
    }
}

void calculateScoresMenu(CandidateList& list) {
    const k03::ScoringBatchResult result = k03::calculateAllScores(list);
    printScoringSummary(result);
    std::cout << "Hanya record VALID dengan M1 dan M2 lengkap yang mendapat "
                 "S = 0.50*M1 + 0.50*M2.\n";
}

void showRankingMenu(CandidateList& list) {
    std::cout << "Menghitung ulang M1, M2, dan S sebelum ranking...\n";
    const k03::ScoringBatchResult result = k03::calculateAllScores(list);
    printScoringSummary(result);
    std::cout << "Call trace runtime:\n";
    k03::showRanking(list, std::cout, true, 0);
}

void showHistoryPlaceholder() {
    std::cout << "Riwayat aktivitas (Stack LIFO) diimplementasikan pada tahap "
                 "09; belum ada perubahan data.\n";
}

void saveDatasetPlaceholder() {
    std::cout << "Simpan dataset diimplementasikan pada tahap 09; belum ada "
                 "file yang ditulis.\n";
}

void printMenu() {
    std::cout << "\n=== K03 Pengelolaan dan Pemilahan Sampah - Tahap 08 ===\n"
              << "1. Tampilkan semua record\n"
              << "2. Tambah record\n"
              << "3. Ubah record\n"
              << "4. Hapus record\n"
              << "5. Hitung semua skor (M1 + M2 + S)\n"
              << "6. Tampilkan ranking final + Call Stack trace\n"
              << "7. Cari record berdasarkan ID (Linear Search)\n"
              << "8. Cari record berdasarkan jenis sampah (Linear Search)\n"
              << "9. Riwayat aktivitas (tahap 09)\n"
              << "10. Muat ulang dataset CSV\n"
              << "11. Simpan dataset CSV (tahap 09)\n"
              << "12. Jumlah record\n"
              << "13. Tampilkan peta pointer (debug)\n"
              << "0. Keluar\n"
              << "Pilih menu: ";
}

void mainMenu(CandidateList& list) {
    bool running = true;
    while (running) {
        printMenu();
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cout << "\n";
            break;
        }
        int choice = 0;
        if (!parseIntText(k03::trimCopy(input), choice)) {
            std::cout << "Masukan tidak valid.\n";
            continue;
        }
        switch (choice) {
            case 0:
                running = false;
                break;
            case 1:
                printList(list);
                break;
            case 2:
                addRecord(list);
                break;
            case 3:
                updateRecord(list);
                break;
            case 4:
                deleteRecord(list);
                break;
            case 5:
                calculateScoresMenu(list);
                break;
            case 6:
                showRankingMenu(list);
                break;
            case 7:
                findRecord(list);
                break;
            case 8:
                findRecordByJenis(list);
                break;
            case 9:
                showHistoryPlaceholder();
                break;
            case 10:
                loadDataset(list);
                break;
            case 11:
                saveDatasetPlaceholder();
                break;
            case 12:
                std::cout << "Jumlah record: " << list.count() << '\n';
                break;
            case 13:
                printPointerMap(list);
                break;
            default:
                std::cout << "Menu tidak tersedia.\n";
                break;
        }
    }
}

}  // namespace

int main() {
    CandidateList list;
    loadDataset(list);
    mainMenu(list);
    std::cout << "Keluar.\n";
    return 0;
}
