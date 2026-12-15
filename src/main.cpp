#include "activity_stack.hpp"
#include "algorithms.hpp"
#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "m1.hpp"
#include "m2.hpp"
#include "model.hpp"
#include "ranking.hpp"
#include "scoring.hpp"
#include "validation.hpp"

#include <cstddef>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using k03::Activity;
using k03::ActivityKind;
using k03::ActivityStack;
using k03::Candidate;
using k03::CandidateList;
using k03::LoadOptions;
using k03::LoadResult;
using k03::Node;
using k03::RawRecord;
using k03::RecordStatus;
using k03::SaveResult;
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

void recordActivity(ActivityStack& history, const Activity& activity) {
    if (!history.push(activity)) {
        std::cout << "Peringatan: riwayat penuh (kapasitas "
                  << history.capacity() << "), entri " << activity.aksi
                  << " tidak dicatat. Data aplikasi tetap tersimpan.\n";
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

void addRecord(CandidateList& list, ActivityStack& history) {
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
    recordActivity(history,
                   Activity{ActivityKind::ADD, "TAMBAH",
                            "ID " + validation.candidate.id, std::nullopt,
                            validation.candidate, std::nullopt});
}

void updateRecord(CandidateList& list, ActivityStack& history) {
    std::string id;
    if (!ask("ID yang diubah: ", id)) {
        return;
    }
    const Node* current = list.findNodeById(id);
    if (current == nullptr) {
        std::cout << "ID tidak ditemukan: " << id << '\n';
        return;
    }
    const Candidate previous = current->data;
    std::cout << "Data saat ini:\n";
    printCandidate(previous);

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
    recordActivity(history,
                   Activity{ActivityKind::UPDATE, "UBAH",
                            "ID " + id + " -> " + validation.candidate.id,
                            previous, validation.candidate, std::nullopt});
}

void deleteRecord(CandidateList& list, ActivityStack& history) {
    std::string id;
    if (!ask("ID yang dihapus: ", id)) {
        return;
    }
    const Node* node = list.findNodeById(id);
    if (node == nullptr) {
        std::cout << "ID tidak ditemukan: " << id << '\n';
        return;
    }
    const Candidate removed = node->data;
    if (list.deleteById(id)) {
        std::cout << "Record dihapus: " << id << '\n';
        recordActivity(history,
                       Activity{ActivityKind::DELETE, "HAPUS", "ID " + id,
                                removed, std::nullopt, std::nullopt});
    } else {
        std::cout << "Gagal menghapus record: " << id << '\n';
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

void loadCsvMenu(CandidateList& list, ActivityStack& history) {
    std::string path;
    if (!ask("Path CSV yang dimuat [data/dataset_synthetic.csv]: ", path)) {
        return;
    }
    if (path.empty()) {
        path = "data/dataset_synthetic.csv";
    }

    const std::vector<Candidate> snapshot = list.toVector();
    LoadOptions options;
    options.requireAllValid = true;
    const LoadResult result = k03::loadCsv(path, list, options);
    if (!result.ok) {
        std::cout << "Gagal memuat CSV";
        if (result.errorLine != 0) {
            std::cout << " pada baris " << result.errorLine;
        }
        std::cout << ": " << result.error << '\n';
        std::cout << "Data aktif tidak berubah (load transactional).\n";
        return;
    }
    std::cout << "CSV dimuat: " << result.recordsLoaded << " record dari "
              << path << ".\n";
    recordActivity(history,
                   Activity{ActivityKind::LOAD, "MUAT",
                            path + " (" + std::to_string(result.recordsLoaded) +
                                " record)",
                            std::nullopt, std::nullopt, snapshot});
}

void saveCsvMenu(const CandidateList& list, ActivityStack& history) {
    std::string path;
    if (!ask("Path CSV tujuan [data/dataset_hasil.csv]: ", path)) {
        return;
    }
    if (path.empty()) {
        path = "data/dataset_hasil.csv";
    }
    const SaveResult result = k03::saveCsv(path, list);
    if (!result.ok) {
        std::cout << "Gagal menyimpan: " << result.error << '\n';
        return;
    }
    std::cout << "Dataset disimpan: " << result.recordsWritten
              << " record ke " << path << ".\n";
    recordActivity(history,
                   Activity{ActivityKind::SAVE, "SIMPAN",
                            path + " (" + std::to_string(result.recordsWritten) +
                                " record)",
                            std::nullopt, std::nullopt, std::nullopt});
}

void showHistory(const ActivityStack& history) {
    std::cout << "Riwayat aktivitas (Stack LIFO): " << history.size() << "/"
              << history.capacity() << " entri.\n";
    if (history.isEmpty()) {
        std::cout << "Riwayat kosong (underflow jika pop/peek).\n";
        return;
    }
    for (std::size_t offset = 0; offset < history.size(); ++offset) {
        const Activity* activity = history.fromTop(offset);
        if (activity == nullptr) {
            break;
        }
        std::cout << (offset == 0 ? "[TOP] " : "      ") << (offset + 1)
                  << ". " << activity->aksi << " - " << activity->detail
                  << '\n';
    }
    std::cout << "Entri TOP adalah aktivitas terakhir; urutan ini adalah LIFO.\n";
}

void undoLastActivity(CandidateList& list, ActivityStack& history) {
    Activity activity;
    if (!history.pop(activity)) {
        std::cout << "Riwayat kosong: undo gagal (underflow).\n";
        return;
    }

    std::string error;
    switch (activity.kind) {
        case ActivityKind::ADD:
            if (!activity.after.has_value()) {
                std::cout << "Undo TAMBAH gagal: data pemulihan tidak ada.\n";
            } else if (list.deleteById(activity.after->id)) {
                std::cout << "Undo TAMBAH: record " << activity.after->id
                          << " dihapus.\n";
            } else {
                std::cout << "Undo TAMBAH gagal: record "
                          << activity.after->id << " tidak ditemukan.\n";
            }
            break;
        case ActivityKind::UPDATE:
            if (!activity.before.has_value() || !activity.after.has_value()) {
                std::cout << "Undo UBAH gagal: data pemulihan tidak ada.\n";
            } else if (list.updateById(activity.after->id, *activity.before,
                                       error)) {
                std::cout << "Undo UBAH: record " << activity.after->id
                          << " dikembalikan ke data sebelumnya.\n";
            } else {
                std::cout << "Undo UBAH gagal: " << error << '\n';
            }
            break;
        case ActivityKind::DELETE:
            if (!activity.before.has_value()) {
                std::cout << "Undo HAPUS gagal: data pemulihan tidak ada.\n";
            } else if (list.append(*activity.before, error)) {
                std::cout << "Undo HAPUS: record " << activity.before->id
                          << " dipulihkan.\n";
            } else {
                std::cout << "Undo HAPUS gagal: " << error << '\n';
            }
            break;
        case ActivityKind::LOAD:
            if (!activity.beforeAll.has_value()) {
                std::cout << "Undo MUAT gagal: snapshot data tidak ada.\n";
            } else {
                CandidateList restored;
                bool ok = true;
                for (const Candidate& candidate : *activity.beforeAll) {
                    if (!restored.append(candidate, error)) {
                        ok = false;
                        break;
                    }
                }
                if (!ok) {
                    std::cout << "Undo MUAT gagal: " << error << '\n';
                } else {
                    list = std::move(restored);
                    std::cout << "Undo MUAT: data sebelum load dipulihkan ("
                              << list.count() << " record).\n";
                }
            }
            break;
        case ActivityKind::SAVE:
            std::cout << "Undo SIMPAN: simpan tidak mengubah data; entri "
                         "di-pop dari stack.\n";
            break;
    }
}

void printMenu() {
    std::cout << "\n=== K03 Pengelolaan dan Pemilahan Sampah - Final (data sintetis) ===\n"
              << "1. Tampilkan semua record\n"
              << "2. Tambah record\n"
              << "3. Ubah record\n"
              << "4. Hapus record\n"
              << "5. Hitung semua skor (M1 + M2 + S)\n"
              << "6. Tampilkan ranking final + Call Stack trace\n"
              << "7. Cari record berdasarkan ID (Linear Search)\n"
              << "8. Cari record berdasarkan jenis sampah (Linear Search)\n"
              << "9. Riwayat aktivitas (Stack LIFO)\n"
              << "10. Muat CSV transactional\n"
              << "11. Simpan dataset CSV\n"
              << "12. Jumlah record\n"
              << "13. Tampilkan peta pointer (debug)\n"
              << "14. Undo aktivitas terakhir (LIFO)\n"
              << "0. Keluar\n"
              << "Pilih menu: ";
}

void mainMenu(CandidateList& list, ActivityStack& history) {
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
                addRecord(list, history);
                break;
            case 3:
                updateRecord(list, history);
                break;
            case 4:
                deleteRecord(list, history);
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
                showHistory(history);
                break;
            case 10:
                loadCsvMenu(list, history);
                break;
            case 11:
                saveCsvMenu(list, history);
                break;
            case 12:
                std::cout << "Jumlah record: " << list.count() << '\n';
                break;
            case 13:
                printPointerMap(list);
                break;
            case 14:
                undoLastActivity(list, history);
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
    ActivityStack history;
    loadDataset(list);
    mainMenu(list, history);
    std::cout << "Keluar.\n";
    return 0;
}
