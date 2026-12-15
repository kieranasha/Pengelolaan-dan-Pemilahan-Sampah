#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "m1.hpp"
#include "m2.hpp"
#include "model.hpp"
#include "scoring.hpp"
#include "validation.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace k03;

namespace {

struct NumStats {
    std::size_t n = 0;
    double min = 0;
    double max = 0;
    double mean = 0;
    double median = 0;
};

std::string fmt(double v) {
    std::ostringstream o;
    o << std::fixed << std::setprecision(2) << v;
    return o.str();
}

NumStats stats(std::vector<double> v) {
    NumStats s;
    if (v.empty()) return s;
    std::sort(v.begin(), v.end());
    s.n = v.size();
    s.min = v.front();
    s.max = v.back();
    double sum = 0;
    for (double x : v) sum += x;
    s.mean = sum / static_cast<double>(v.size());
    if (v.size() % 2 == 1) s.median = v[v.size() / 2];
    else s.median = (v[v.size() / 2 - 1] + v[v.size() / 2]) / 2.0;
    return s;
}

void printStats(const std::string& name, const std::vector<double>& v, const std::string& unit) {
    NumStats s = stats(v);
    std::cout << "- " << name << " (n=" << s.n << (unit.empty()?"":", "+unit) << "): min=" << fmt(s.min)
              << ", max=" << fmt(s.max) << ", mean=" << fmt(s.mean) << ", median=" << fmt(s.median) << "\n";
}

struct Scenario {
    std::string name;
    int m1Jenis;
    int m1Kont;
    int m1Kar;
    int m2Bahaya;
    int m2Pot;
    int m2Vol;
    int wM1;
    int wM2;
};

struct RowScore {
    std::string id;
    double m1;
    double m2;
    double s;
};

RowScore scoreWith(const Candidate& c, const Scenario& sc,
                   double minK, double maxK, double minP, double maxP, double minV, double maxV) {
    double sj=0, sk=0, sm=0, sb=0, sp=0, sv=0;
    scoreJenisSampah(c.jenisSampah, sj);
    scoreKarakteristikMaterial(c.karakteristikMaterial, sm);
    sk = normalizeCostScore(c.kontaminasiPersen.value_or(0), minK, maxK);
    scoreTingkatBahaya(c.tingkatBahaya.value_or(0), sb);
    sp = normalizeBenefitScore(c.potensiDaurUlangPersen.value_or(0), minP, maxP);
    sv = normalizeBenefitScore(c.volumeKgPerHari.value_or(0), minV, maxV);
    double m1 = (sc.m1Jenis/100.0)*sj + (sc.m1Kont/100.0)*sk + (sc.m1Kar/100.0)*sm;
    double m2 = (sc.m2Bahaya/100.0)*sb + (sc.m2Pot/100.0)*sp + (sc.m2Vol/100.0)*sv;
    double s = (sc.wM1/100.0)*m1 + (sc.wM2/100.0)*m2;
    return {c.id, m1, m2, s};
}

} // namespace

int main(int argc, char** argv) {
    std::string path = "data/dataset_synthetic.csv";
    if (argc > 1) path = argv[1];
    std::cout << "=== VALIDASI DATASET K03 ===\n";
    std::cout << "File: " << path << "\n\n";

    // Raw header/count checks
    std::ifstream in(path);
    if (!in) {
        std::cout << "FAIL: file tidak dapat dibuka\n";
        return 1;
    }
    std::string header;
    if (!std::getline(in, header)) {
        std::cout << "FAIL: file kosong/header tidak terbaca\n";
        return 1;
    }
    // strip CR
    if (!header.empty() && header.back() == '\r') header.pop_back();
    const std::string expectedHeader = "id,jenis_sampah,kontaminasi_persen,karakteristik_material,tingkat_bahaya,potensi_daur_ulang_persen,volume_kg_per_hari,data_origin,seed";
    std::cout << "[HEADER] " << (header == expectedHeader ? "PASS" : "FAIL") << "\n";
    if (header != expectedHeader) {
        std::cout << "  expected: " << expectedHeader << "\n";
        std::cout << "  actual:   " << header << "\n";
    }
    std::size_t lineCount = 0;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) ++lineCount;
    }
    std::cout << "[JUMLAH_BARIS_DATA] " << lineCount << " (harus 30): " << (lineCount == 30 ? "PASS" : "FAIL") << "\n\n";

    // Load via project loader (strict)
    CandidateList list;
    LoadOptions opt; opt.requireAllValid = true; opt.expectedCount = 30;
    LoadResult lr = loadCsv(path, list, opt);
    std::cout << "[LOAD_STRICT] " << (lr.ok ? "PASS" : "FAIL") << " records=" << lr.recordsLoaded;
    if (!lr.ok) std::cout << " error_line=" << lr.errorLine << " error=" << lr.error;
    std::cout << "\n";

    // Collect records
    std::vector<Candidate> recs;
    for (Node* n = list.head(); n; n = n->next) recs.push_back(n->data);
    std::cout << "[COUNT_IN_LIST] " << recs.size() << " (harus 30): " << (recs.size() == 30 ? "PASS" : "FAIL") << "\n";

    // ID uniqueness
    std::set<std::string> ids;
    bool dup = false;
    for (auto& r : recs) { if (!ids.insert(r.id).second) { dup = true; std::cout << "  DUP_ID: " << r.id << "\n"; } }
    std::cout << "[ID_UNIK] " << ids.size() << " unik: " << ((!dup && ids.size()==recs.size()) ? "PASS" : "FAIL") << "\n";

    // Status, categories, ranges, missing
    std::map<std::string,int> freqJenis, freqKar, freqStatus;
    int missing=0, invalid=0, outOfRange=0, badCat=0;
    for (auto& r : recs) {
        freqJenis[r.jenisSampah]++;
        freqKar[r.karakteristikMaterial]++;
        freqStatus[statusToString(r.status)]++;
        if (r.status == RecordStatus::DATA_INCOMPLETE) missing++;
        if (r.status == RecordStatus::INVALID) invalid++;
        // range checks
        if (r.kontaminasiPersen && (*r.kontaminasiPersen < 0 || *r.kontaminasiPersen > 100)) outOfRange++;
        if (r.potensiDaurUlangPersen && (*r.potensiDaurUlangPersen < 0 || *r.potensiDaurUlangPersen > 100)) outOfRange++;
        if (r.tingkatBahaya && (*r.tingkatBahaya < 0 || *r.tingkatBahaya > 4)) outOfRange++;
        if (r.volumeKgPerHari && (*r.volumeKgPerHari <= 0 || *r.volumeKgPerHari > 500)) outOfRange++; // project spec >0 and observed <=500
        if (!isJenisValid(r.jenisSampah) && !r.jenisSampah.empty()) badCat++;
        if (!isKarakteristikValid(r.karakteristikMaterial) && !r.karakteristikMaterial.empty()) badCat++;
    }
    std::cout << "[STATUS] ";
    for (auto& kv : freqStatus) std::cout << kv.first << "=" << kv.second << " ";
    std::cout << "\n";
    std::cout << "[MISSING/DATA_INCOMPLETE] " << missing << " (harus 0 untuk dataset utama): " << (missing==0?"PASS":"FAIL") << "\n";
    std::cout << "[INVALID] " << invalid << " (harus 0): " << (invalid==0?"PASS":"FAIL") << "\n";
    std::cout << "[OUT_OF_RANGE] " << outOfRange << " (harus 0): " << (outOfRange==0?"PASS":"FAIL") << "\n";
    std::cout << "[UNKNOWN_CATEGORY_STORED] " << badCat << " (harus 0): " << (badCat==0?"PASS":"FAIL") << "\n";

    std::cout << "\n[FREKUENSI_JENIS_SAMPAH]\n";
    for (auto& kv : freqJenis) std::cout << "  " << kv.first << ": " << kv.second << "\n";
    std::cout << "[FREKUENSI_KARAKTERISTIK]\n";
    for (auto& kv : freqKar) std::cout << "  " << kv.first << ": " << kv.second << "\n";

    // Descriptive stats
    std::vector<double> kont, pot, vol; std::vector<double> bah;
    for (auto& r : recs) {
        if (r.kontaminasiPersen) kont.push_back(*r.kontaminasiPersen);
        if (r.potensiDaurUlangPersen) pot.push_back(*r.potensiDaurUlangPersen);
        if (r.volumeKgPerHari) vol.push_back(*r.volumeKgPerHari);
        if (r.tingkatBahaya) bah.push_back(static_cast<double>(*r.tingkatBahaya));
    }
    std::cout << "\n[STATISTIK_DESKRIPTIF]\n";
    printStats("Kontaminasi", kont, "%");
    printStats("Tingkat bahaya", bah, "level 0-4");
    printStats("Potensi daur ulang", pot, "%");
    printStats("Volume sampah", vol, "kg/hari");

    // Baseline scoring
    ScoringBatchResult sr = calculateAllScores(list);
    std::cout << "\n[SCORING_BASELINE]\n";
    std::cout << "  valid=" << sr.validCount << " m1_calculated=" << sr.m1.calculatedCount
              << " m2_calculated=" << sr.m2.calculatedCount << " final_calculated=" << sr.finalCalculatedCount
              << " failed=" << sr.failedCount << "\n";
    std::cout << "  M1 range kontaminasi: min=" << fmt(sr.m1.minimumKontaminasi) << " max=" << fmt(sr.m1.maximumKontaminasi)
              << " rangeAvailable=" << (sr.m1.rangeAvailable?"yes":"no") << "\n";
    std::cout << "  M2 range potensi: min=" << fmt(sr.m2.minimumPotensiDaurUlang) << " max=" << fmt(sr.m2.maximumPotensiDaurUlang)
              << " rangeAvailable=" << (sr.m2.rangeAvailable?"yes":"no") << "\n";
    std::cout << "  M2 range volume: min=" << fmt(sr.m2.minimumVolume) << " max=" << fmt(sr.m2.maximumVolume) << "\n";

    std::vector<double> m1v,m2v,sv, skj,skk,skm,skb,skp,skv;
    std::vector<Candidate> scored;
    for (Node* n=list.head(); n; n=n->next) {
        if (hasFinalScore(n->data)) {
            scored.push_back(n->data);
            m1v.push_back(n->data.m1); m2v.push_back(n->data.m2); sv.push_back(n->data.skorAkhir);
            skj.push_back(n->data.skorJenis); skk.push_back(n->data.skorKontaminasi); skm.push_back(n->data.skorKarakteristik);
            skb.push_back(n->data.skorBahaya); skp.push_back(n->data.skorDaurUlang); skv.push_back(n->data.skorVolume);
        }
    }
    std::cout << "\n[RINGKASAN_SKOR_BASELINE] (hanya record VALID terskor, n=" << scored.size() << ")\n";
    printStats("Skor jenis (M1)", skj, "0-100");
    printStats("Skor kontaminasi COST (M1)", skk, "0-100");
    printStats("Skor karakteristik (M1)", skm, "0-100");
    printStats("M1", m1v, "0-100");
    printStats("Skor bahaya ordinal (M2)", skb, "0-100");
    printStats("Skor potensi BENEFIT (M2)", skp, "0-100");
    printStats("Skor volume URGENCY (M2)", skv, "0-100");
    printStats("M2", m2v, "0-100");
    printStats("Skor akhir S", sv, "0-100");

    // Derived consistency check (recompute)
    int inconsistencies = 0;
    for (auto& c : scored) {
        double expectedM1 = 0.50*c.skorJenis + 0.30*c.skorKontaminasi + 0.20*c.skorKarakteristik;
        double expectedM2 = 0.40*c.skorBahaya + 0.35*c.skorDaurUlang + 0.25*c.skorVolume;
        double expectedS = 0.50*expectedM1 + 0.50*expectedM2;
        auto close = [](double a,double b){ return std::fabs(a-b) <= 1e-9; };
        if (!close(c.m1, expectedM1) || !close(c.m2, expectedM2) || !close(c.skorAkhir, expectedS)) {
            inconsistencies++;
            std::cout << "  INCONSISTENT " << c.id << "\n";
        }
    }
    std::cout << "\n[KONSISTENSI_TURUNAN] M1/M2/S cocok formula: " << (inconsistencies==0?"PASS":"FAIL")
              << " (inkonsistensi=" << inconsistencies << ")\n";

    // Normalization / max==min / division by zero checks
    std::cout << "\n[CEK_NORMALISASI_DAN_BATAS]\n";
    std::cout << "  COST contoh (min=0,max=100,nilai=0): " << fmt(normalizeCostScore(0,0,100)) << " (harus 100.00)\n";
    std::cout << "  COST contoh (min=0,max=100,nilai=100): " << fmt(normalizeCostScore(100,0,100)) << " (harus 0.00)\n";
    std::cout << "  COST max==min (nilai=5,min=5,max=5): " << fmt(normalizeCostScore(5,5,5)) << " (harus 50.00)\n";
    std::cout << "  BENEFIT contoh (min=0,max=100,nilai=0): " << fmt(normalizeBenefitScore(0,0,100)) << " (harus 0.00)\n";
    std::cout << "  BENEFIT contoh (min=0,max=100,nilai=100): " << fmt(normalizeBenefitScore(100,0,100)) << " (harus 100.00)\n";
    std::cout << "  BENEFIT max==min (nilai=5,min=5,max=5): " << fmt(normalizeBenefitScore(5,5,5)) << " (harus 50.00)\n";
    bool normOk = std::fabs(normalizeCostScore(5,5,5)-50.0)<1e-9 && std::fabs(normalizeBenefitScore(5,5,5)-50.0)<1e-9;
    std::cout << "  Hasil max==min aman (tanpa pembagian nol): " << (normOk?"PASS":"FAIL") << "\n";

    // Outlier / unit mismatch check (simple)
    std::cout << "\n[CEK_OUTLIER_UNIT]\n";
    std::cout << "  Rentang kontaminasi dalam [0,100]: " << ((stats(kont).min>=0 && stats(kont).max<=100)?"PASS":"FAIL") << "\n";
    std::cout << "  Rentang potensi dalam [0,100]: " << ((stats(pot).min>=0 && stats(pot).max<=100)?"PASS":"FAIL") << "\n";
    std::cout << "  Rentang volume dalam (0,500]: " << ((stats(vol).min>0 && stats(vol).max<=500)?"PASS":"FAIL") << "\n";
    std::cout << "  Rentang bahaya integer 0-4: " << ((stats(bah).min>=0 && stats(bah).max<=4)?"PASS":"FAIL") << "\n";
    // simple IQR outliers for volume
    std::vector<double> vs=vol; std::sort(vs.begin(),vs.end());
    auto q = [&](double p){ double idx=p*(vs.size()-1); std::size_t lo=(std::size_t)std::floor(idx); std::size_t hi=(std::size_t)std::ceil(idx); return vs[lo]*(hi-idx)+vs[hi]*(idx-lo); };
    double q1=q(0.25), q3=q(0.75), iqr=q3-q1; double loFence=q1-1.5*iqr, hiFence=q3+1.5*iqr;
    int outN=0; for(double x:vs) if(x<loFence||x>hiFence) outN++;
    std::cout << "  Volume IQR (Q1="<<fmt(q1)<<", Q3="<<fmt(q3)<<", IQR="<<fmt(iqr)<<", fence=["<<fmt(loFence)<<","<<fmt(hiFence)<<"]): outlier="<<outN<<"\n";
    std::cout << "  Catatan: outlier IQR diperiksa sebagai kewajaran statistik data sintetis, bukan kesalahan otomatis.\n";

    // Relationships (synthetic, not causal)
    std::cout << "\n[HUBUNGAN_VARIABEL_SINTETIS] (deskriptif, bukan bukti empiris/kausal)\n";
    struct Agg { double sumK=0,sumB=0,sumP=0,sumV=0; int n=0; };
    std::map<std::string,Agg> byJenis;
    for (auto& c : scored) {
        auto &a = byJenis[c.jenisSampah]; a.n++; a.sumK+=c.kontaminasiPersen.value_or(0); a.sumB+=c.tingkatBahaya.value_or(0);
        a.sumP+=c.potensiDaurUlangPersen.value_or(0); a.sumV+=c.volumeKgPerHari.value_or(0);
    }
    std::cout << "  Rata-rata per jenis (kontaminasi%, bahaya, potensi%, volume kg/hari):\n";
    for (auto& kv : byJenis) {
        const auto& a=kv.second; double dn=a.n? (double)a.n:1.0;
        std::cout << "    " << kv.first << " (n="<<a.n<<"): kont="<<fmt(a.sumK/dn)
                  << " bahaya="<<fmt(a.sumB/dn) << " potensi="<<fmt(a.sumP/dn) << " volume="<<fmt(a.sumV/dn) << "\n";
    }
    // simple correlation kontaminasi vs potensi
    double meanK=std::accumulate(kont.begin(),kont.end(),0.0)/kont.size();
    double meanP=std::accumulate(pot.begin(),pot.end(),0.0)/pot.size();
    double num=0,dk=0,dp=0;
    for (size_t i=0;i<scored.size();++i){ double x=scored[i].kontaminasiPersen.value_or(0)-meanK; double y=scored[i].potensiDaurUlangPersen.value_or(0)-meanP; num+=x*y; dk+=x*x; dp+=y*y; }
    double corr = (dk>0&&dp>0)? (num/std::sqrt(dk*dp)) : 0;
    std::cout << "  Korelasi Pearson kontaminasi vs potensi daur ulang: " << fmt(corr) << " (deskriptif sintetis)\n";

    // Sensitivity WHAT-IF (baseline unchanged)
    std::cout << "\n[SENSITIVITAS_BOBOT_WHAT_IF] (baseline tidak diubah)\n";
    std::cout << "  Baseline: M1=Jenis50/Kont30/Kar20, M2=Bahaya40/Potensi35/Volume25, Final=M1 50/M2 50\n";
    std::vector<Scenario> scenarios = {
        {"Baseline (rujukan)", 50,30,20, 40,35,25, 50,50},
        {"WHAT-IF A: Final M1 60 / M2 40", 50,30,20, 40,35,25, 60,40},
        {"WHAT-IF B: Final M1 40 / M2 60", 50,30,20, 40,35,25, 40,60},
        {"WHAT-IF C: M1 kontaminasi lebih ditekankan (40/40/20)", 40,40,20, 40,35,25, 50,50},
        {"WHAT-IF D: M2 bahaya lebih ditekankan (60/20/20)", 50,30,20, 60,20,20, 50,50}
    };
    // get ranges from baseline result
    double minK=sr.m1.minimumKontaminasi, maxK=sr.m1.maximumKontaminasi;
    double minP=sr.m2.minimumPotensiDaurUlang, maxP=sr.m2.maximumPotensiDaurUlang;
    double minV=sr.m2.minimumVolume, maxV=sr.m2.maximumVolume;

    // baseline ranking
    std::vector<RowScore> base;
    for (auto& c: scored) base.push_back(scoreWith(c, scenarios[0], minK,maxK,minP,maxP,minV,maxV));
    std::sort(base.begin(), base.end(), [](auto&a,auto&b){ if(std::fabs(a.s-b.s)>1e-9) return a.s>b.s; if(std::fabs(a.m1-b.m1)>1e-9) return a.m1>b.m1; return a.id<b.id; });
    std::map<std::string,int> baseRank;
    for (size_t i=0;i<base.size();++i) baseRank[base[i].id]=(int)i+1;
    std::cout << "  Top 5 baseline: ";
    for (size_t i=0;i<5 && i<base.size();++i) std::cout << base[i].id << "(S="<<fmt(base[i].s)<<") ";
    std::cout << "\n";

    for (size_t si=1; si<scenarios.size(); ++si) {
        auto &sc = scenarios[si];
        std::vector<RowScore> rows;
        for (auto& c: scored) rows.push_back(scoreWith(c, sc, minK,maxK,minP,maxP,minV,maxV));
        std::sort(rows.begin(), rows.end(), [](auto&a,auto&b){ if(std::fabs(a.s-b.s)>1e-9) return a.s>b.s; if(std::fabs(a.m1-b.m1)>1e-9) return a.m1>b.m1; return a.id<b.id; });
        std::map<std::string,int> rk;
        for (size_t i=0;i<rows.size();++i) rk[rows[i].id]=(int)i+1;
        int changed=0; int maxShift=0; std::string maxShiftId;
        for (auto& kv : baseRank) { int sh=std::abs(kv.second - rk[kv.first]); if(sh>0) changed++; if(sh>maxShift){maxShift=sh; maxShiftId=kv.first;} }
        std::cout << "  " << sc.name << "\n";
        std::cout << "    Top 5: ";
        for (size_t i=0;i<5 && i<rows.size();++i) std::cout << rows[i].id << "(S="<<fmt(rows[i].s)<<") ";
        std::cout << "\n";
        std::cout << "    Peringkat berubah: " << changed << "/30; pergeseran maks: " << maxShift << " (ID " << maxShiftId << ")\n";
        std::cout << "    Posisi baseline Top3 pada skenario: ";
        for (size_t i=0;i<3 && i<base.size();++i) std::cout << base[i].id << "->#" << rk[base[i].id] << " ";
        std::cout << "\n";
    }

    std::cout << "\n[KETERBATASAN]\n";
    std::cout << "  - Data sintetis/fiktif (seed 42); bukan bukti empiris, kausal, keselamatan, atau kebijakan.\n";
    std::cout << "  - 30 record kecil; statistik deskriptif tidak digeneralisasi.\n";
    std::cout << "  - Normalisasi min-max tergantung dataset/skenario; skor tidak dibandingkan lintas dataset.\n";
    std::cout << "  - Sensitivitas adalah WHAT-IF terpisah; bobot baseline resmi tidak diubah.\n";
    std::cout << "  - Label B3/berbahaya hanya simulasi administratif, bukan instruksi penanganan berbahaya.\n";
    std::cout << "\n=== SELESAI ===\n";
    return 0;
}
