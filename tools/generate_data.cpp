#include <algorithm>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace {

struct Record {
    std::string id;
    std::string jenis;
    double kontaminasi = 0.0;
    std::string karakteristik;
    int bahaya = 0;
    double potensi = 0.0;
    double volume = 0.0;
    std::string origin;
    unsigned seed = 42;
};

double clampValue(double value, double low, double high) {
    return std::max(low, std::min(value, high));
}

double normalClamped(std::mt19937& rng, double mean, double sd, double low, double high) {
    std::normal_distribution<double> dist(mean, sd);
    return clampValue(dist(rng), low, high);
}

double lognormalClamped(std::mt19937& rng, double median, double sigma, double low, double high) {
    std::lognormal_distribution<double> dist(std::log(median), sigma);
    return clampValue(dist(rng), low, high);
}

int uniformInt(std::mt19937& rng, int low, int high) {
    std::uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

std::string pickWeighted(std::mt19937& rng,
                         const std::vector<std::pair<std::string, double>>& options) {
    std::vector<double> weights;
    weights.reserve(options.size());
    for (const auto& option : options) {
        weights.push_back(option.second);
    }
    std::discrete_distribution<std::size_t> dist(weights.begin(), weights.end());
    return options[dist(rng)].first;
}

void manualShuffle(std::vector<std::string>& values, std::mt19937& rng) {
    for (std::size_t i = values.size(); i > 1; --i) {
        std::uniform_int_distribution<std::size_t> dist(0, i - 1);
        std::swap(values[i - 1], values[dist(rng)]);
    }
}

void fillByType(Record& record, std::mt19937& rng) {
    if (record.jenis == "ORGANIK") {
        record.karakteristik = pickWeighted(rng, {{"MUDAH_TERURAI", 0.80}, {"RESIDU", 0.20}});
        record.kontaminasi = normalClamped(rng, 25.0, 10.0, 5.0, 45.0);
        record.bahaya = uniformInt(rng, 0, 1);
        record.potensi = normalClamped(rng, 58.0, 12.0, 30.0, 85.0);
        record.volume = lognormalClamped(rng, 120.0, 0.50, 10.0, 400.0);
    } else if (record.jenis == "ANORGANIK_DAUR_ULANG") {
        record.karakteristik = pickWeighted(rng, {{"DAPAT_DIDAUR_ULANG", 0.85}, {"RESIDU", 0.15}});
        record.kontaminasi = normalClamped(rng, 14.0, 6.0, 2.0, 28.0);
        record.bahaya = uniformInt(rng, 0, 1);
        record.potensi = normalClamped(rng, 82.0, 7.0, 60.0, 95.0);
        record.volume = lognormalClamped(rng, 80.0, 0.50, 5.0, 300.0);
    } else if (record.jenis == "RESIDU") {
        record.karakteristik = pickWeighted(rng, {{"RESIDU", 0.90}, {"DAPAT_DIDAUR_ULANG", 0.10}});
        record.kontaminasi = normalClamped(rng, 68.0, 12.0, 45.0, 90.0);
        record.bahaya = uniformInt(rng, 1, 2);
        record.potensi = normalClamped(rng, 10.0, 7.0, 0.0, 25.0);
        record.volume = lognormalClamped(rng, 60.0, 0.50, 5.0, 250.0);
    } else if (record.jenis == "B3") {
        record.karakteristik = pickWeighted(rng, {{"BERBAHAYA", 0.85}, {"RESIDU", 0.15}});
        record.kontaminasi = normalClamped(rng, 45.0, 12.0, 20.0, 70.0);
        record.bahaya = uniformInt(rng, 3, 4);
        record.potensi = normalClamped(rng, 4.0, 3.0, 0.0, 10.0);
        record.volume = lognormalClamped(rng, 20.0, 0.60, 1.0, 100.0);
    } else {
        throw std::runtime_error("kategori tidak dikenal: " + record.jenis);
    }
}

Record& firstOf(std::vector<Record>& records, const std::string& jenis) {
    for (auto& record : records) {
        if (record.jenis == jenis) {
            return record;
        }
    }
    throw std::runtime_error("kategori tidak ditemukan: " + jenis);
}

bool validateRecords(const std::vector<Record>& records, unsigned seed, std::string& error) {
    const std::set<std::string> jenisValid = {"ORGANIK", "ANORGANIK_DAUR_ULANG", "RESIDU", "B3"};
    const std::set<std::string> karakteristikValid = {
        "MUDAH_TERURAI", "DAPAT_DIDAUR_ULANG", "RESIDU", "BERBAHAYA"};

    if (records.size() != 30) {
        error = "jumlah record bukan 30";
        return false;
    }

    std::set<std::string> ids;
    std::set<std::string> jenisDitemukan;
    double minKontaminasi = 101.0;
    double maxKontaminasi = -1.0;
    double minPotensi = 101.0;
    double maxPotensi = -1.0;
    double minVolume = 1e9;
    double maxVolume = -1.0;
    int minBahaya = 99;
    int maxBahaya = -1;

    for (const auto& record : records) {
        if (record.id.empty()) {
            error = "ID kosong";
            return false;
        }
        if (!ids.insert(record.id).second) {
            error = "ID duplikat: " + record.id;
            return false;
        }
        if (jenisValid.count(record.jenis) == 0) {
            error = "kategori jenis tidak valid: " + record.jenis;
            return false;
        }
        if (karakteristikValid.count(record.karakteristik) == 0) {
            error = "kategori karakteristik tidak valid: " + record.karakteristik;
            return false;
        }
        if (!std::isfinite(record.kontaminasi) || record.kontaminasi < 0.0 ||
            record.kontaminasi > 100.0) {
            error = "kontaminasi di luar rentang: " + record.id;
            return false;
        }
        if (!std::isfinite(record.potensi) || record.potensi < 0.0 || record.potensi > 100.0) {
            error = "potensi daur ulang di luar rentang: " + record.id;
            return false;
        }
        if (!std::isfinite(record.volume) || record.volume <= 0.0) {
            error = "volume tidak valid: " + record.id;
            return false;
        }
        if (record.bahaya < 0 || record.bahaya > 4) {
            error = "tingkat bahaya di luar 0-4: " + record.id;
            return false;
        }
        if (record.origin != "SYNTHETIC") {
            error = "data_origin bukan SYNTHETIC: " + record.id;
            return false;
        }
        if (record.seed != seed) {
            error = "seed tidak konsisten: " + record.id;
            return false;
        }

        jenisDitemukan.insert(record.jenis);
        minKontaminasi = std::min(minKontaminasi, record.kontaminasi);
        maxKontaminasi = std::max(maxKontaminasi, record.kontaminasi);
        minPotensi = std::min(minPotensi, record.potensi);
        maxPotensi = std::max(maxPotensi, record.potensi);
        minVolume = std::min(minVolume, record.volume);
        maxVolume = std::max(maxVolume, record.volume);
        minBahaya = std::min(minBahaya, record.bahaya);
        maxBahaya = std::max(maxBahaya, record.bahaya);
    }

    if (jenisDitemukan.size() != jenisValid.size()) {
        error = "tidak semua kategori jenis muncul";
        return false;
    }
    if (minKontaminasi == maxKontaminasi || minPotensi == maxPotensi ||
        minVolume == maxVolume || minBahaya == maxBahaya) {
        error = "variasi indikator tidak cukup";
        return false;
    }
    return true;
}

bool writeCsv(const std::string& path, const std::vector<Record>& records, std::string& error) {
    std::ofstream out(path);
    if (!out) {
        error = "tidak dapat membuka file keluaran: " + path;
        return false;
    }

    out << "id,jenis_sampah,kontaminasi_persen,karakteristik_material,tingkat_bahaya,"
           "potensi_daur_ulang_persen,volume_kg_per_hari,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (const auto& record : records) {
        out << record.id << ',' << record.jenis << ',' << record.kontaminasi << ','
            << record.karakteristik << ',' << record.bahaya << ',' << record.potensi << ','
            << record.volume << ',' << record.origin << ',' << record.seed << '\n';
    }

    if (!out.good()) {
        error = "gagal menulis file keluaran";
        return false;
    }
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    unsigned seed = 42;
    if (argc > 2) {
        std::cerr << "pemakaian: " << argv[0] << " [seed]\n";
        return 2;
    }
    if (argc == 2) {
        try {
            const std::string arg = argv[1];
            std::size_t pos = 0;
            const unsigned long value = std::stoul(arg, &pos);
            if (pos != arg.size()) {
                throw std::invalid_argument("trailing characters");
            }
            seed = static_cast<unsigned>(value);
        } catch (const std::exception&) {
            std::cerr << "seed tidak valid\n";
            return 2;
        }
    }

    std::mt19937 rng(seed);
    std::vector<std::string> jenis;
    jenis.insert(jenis.end(), 9, "ORGANIK");
    jenis.insert(jenis.end(), 8, "ANORGANIK_DAUR_ULANG");
    jenis.insert(jenis.end(), 8, "RESIDU");
    jenis.insert(jenis.end(), 5, "B3");
    manualShuffle(jenis, rng);

    std::vector<Record> records;
    records.reserve(jenis.size());
    for (std::size_t i = 0; i < jenis.size(); ++i) {
        Record record;
        std::ostringstream id;
        id << "K03-" << std::setw(3) << std::setfill('0') << (i + 1);
        record.id = id.str();
        record.jenis = jenis[i];
        record.origin = "SYNTHETIC";
        record.seed = seed;
        fillByType(record, rng);
        records.push_back(record);
    }

    Record& organicEdge = firstOf(records, "ORGANIK");
    organicEdge.kontaminasi = 0.0;
    organicEdge.karakteristik = "MUDAH_TERURAI";
    organicEdge.bahaya = 0;
    organicEdge.potensi = 100.0;
    organicEdge.volume = 5.0;

    Record& recyclableEdge = firstOf(records, "ANORGANIK_DAUR_ULANG");
    recyclableEdge.kontaminasi = 2.0;
    recyclableEdge.karakteristik = "DAPAT_DIDAUR_ULANG";
    recyclableEdge.bahaya = 0;
    recyclableEdge.potensi = 95.0;
    recyclableEdge.volume = 15.0;

    Record& residualEdge = firstOf(records, "RESIDU");
    residualEdge.kontaminasi = 100.0;
    residualEdge.karakteristik = "RESIDU";
    residualEdge.bahaya = 2;
    residualEdge.potensi = 0.0;
    residualEdge.volume = 500.0;

    Record& b3Edge = firstOf(records, "B3");
    b3Edge.kontaminasi = 70.0;
    b3Edge.karakteristik = "BERBAHAYA";
    b3Edge.bahaya = 4;
    b3Edge.potensi = 0.0;
    b3Edge.volume = 1.0;

    std::string error;
    if (!validateRecords(records, seed, error)) {
        std::cerr << "validasi gagal: " << error << '\n';
        return 1;
    }

    std::error_code ec;
    std::filesystem::create_directories("data", ec);
    if (ec) {
        std::cerr << "tidak dapat membuat direktori data: " << ec.message() << '\n';
        return 1;
    }

    const std::string outputPath = "data/dataset_synthetic.csv";
    if (!writeCsv(outputPath, records, error)) {
        std::cerr << "gagal menulis dataset: " << error << '\n';
        return 1;
    }

    std::cout << "dataset=" << outputPath << " records=" << records.size() << " seed=" << seed
              << " data_origin=SYNTHETIC\n";
    return 0;
}
