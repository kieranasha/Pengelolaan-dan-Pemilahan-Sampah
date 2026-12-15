# Laporan Validasi Data, Statistik, dan Sensitivitas — K03

Tanggal: 2026-12-14  
Tahap: 11 (validasi data, statistik, dan sensitivitas)  
Dataset: `data/dataset_synthetic.csv` (30 record sintetis, seed 42, `data_origin=SYNTHETIC`)

## 1. Metode dan bukti

Validasi dijalankan dengan program C++17 `tools/validate_dataset.cpp` (menggunakan loader/validator/model/scoring proyek yang sama) dan log hasil aktual.

Perintah yang dijalankan:

| Perintah | Hasil | Log |
|---|---|---|
| `g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tools/validate_dataset.cpp src/model.cpp src/validation.cpp src/linked_list.cpp src/csv_loader.cpp src/activity_stack.cpp src/algorithms.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/opencode/validate_dataset` | PASS (exit 0) | `docs/logs/stage11_validation.log` |
| `/tmp/opencode/validate_dataset` | PASS (exit 0, semua cek utama PASS) | `docs/logs/stage11_validation.log` |

Catatan: Python tidak digunakan sebagai implementasi/generator/validator utama. Python hanya dipakai untuk penulisan file laporan/log oleh agen (bukan perhitungan validasi).

## 2. Hasil validasi struktur dan integritas data

| Cek | Hasil aktual | Status |
|---|---|---|
| Header CSV | Sesuai skema 9 kolom yang diharapkan | PASS |
| Jumlah baris data | 30 (harus 30) | PASS |
| Load strict proyek (`requireAllValid=true`, `expectedCount=30`) | OK, records=30 | PASS |
| ID unik | 30 unik, duplikat 0 | PASS |
| Status record | VALID=30 | PASS |
| DATA_INCOMPLETE | 0 | PASS |
| INVALID | 0 | PASS |
| Nilai di luar rentang | 0 | PASS |
| Kategori tak dikenal tersimpan | 0 | PASS |
| Konsistensi turunan M1/M2/S | Cocok formula, inkonsistensi=0 | PASS |

Frekuensi kategori (aktual):

- Jenis sampah: `ANORGANIK_DAUR_ULANG=8`, `B3=5`, `ORGANIK=9`, `RESIDU=8` (total 30).
- Karakteristik material: `BERBAHAYA=5`, `DAPAT_DIDAUR_ULANG=6`, `MUDAH_TERURAI=8`, `RESIDU=11` (total 30).

## 3. Statistik deskriptif (aktual, data sintetis)

| Variabel | n | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|---:|
| Kontaminasi (%) | 30 | 0.00 | 100.00 | 36.48 | 31.80 |
| Tingkat bahaya (level 0–4) | 30 | 0.00 | 4.00 | 1.30 | 1.00 |
| Potensi daur ulang (%) | 30 | 0.00 | 100.00 | 44.90 | 54.38 |
| Volume sampah (kg/hari) | 30 | 1.00 | 500.00 | 101.65 | 68.44 |

Ringkasan skor baseline (hanya record VALID terskor, n=30):

| Komponen | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| Skor jenis (M1) | 0.00 | 100.00 | 56.67 | 75.00 |
| Skor kontaminasi COST (M1) | 0.00 | 100.00 | 63.52 | 68.19 |
| Skor karakteristik (M1) | 0.00 | 100.00 | 53.67 | 30.00 |
| M1 | 9.00 | 100.00 | 58.12 | 73.79 |
| Skor bahaya ordinal (M2) | 0.00 | 100.00 | 32.50 | 25.00 |
| Skor potensi BENEFIT (M2) | 0.00 | 100.00 | 44.90 | 54.38 |
| Skor volume URGENCY (M2) | 0.00 | 100.00 | 20.17 | 13.51 |
| M2 | 12.03 | 47.27 | 33.76 | 35.22 |
| Skor akhir S | 20.86 | 67.60 | 45.94 | 52.28 |

## 4. Pemeriksaan normalisasi, max==min, dan pembagian nol

Hasil cek aktual:

- COST contoh: min=0,max=100,nilai=0 → 100.00; nilai=100 → 0.00 (PASS).
- BENEFIT contoh: min=0,max=100,nilai=0 → 0.00; nilai=100 → 100.00 (PASS).
- `max == min` (contoh nilai=5,min=5,max=5): COST=50.00, BENEFIT=50.00 (PASS, tanpa pembagian nol).

Rentang dataset baseline (dari scoring): kontaminasi min=0.00 max=100.00; potensi min=0.00 max=100.00; volume min=1.00 max=500.00. Tidak ada kasus `max==min` pada indikator min–max dataset baseline ini.

## 5. Pemeriksaan outlier dan kesesuaian unit

- Rentang kontaminasi dalam [0,100]: PASS.
- Rentang potensi dalam [0,100]: PASS.
- Rentang volume dalam (0,500]: PASS.
- Rentang bahaya integer 0–4: PASS.

Volume (IQR): Q1=35.87, Q3=130.78, IQR=94.91, fence=[-106.49, 273.15], outlier=3.

Interpretasi: 3 nilai volume berada di atas pagar atas IQR (nilai tinggi, masih dalam rentang valid <=500). Ini **bukan kesalahan otomatis**; untuk data sintetis kecil, ini dicatat sebagai catatan kewajaran/sebaran, bukan bukti anomali lapangan.

## 6. Hubungan variabel (deskriptif, sintetis, bukan kausal)

Rata-rata per jenis sampah (aktual):

| Jenis (n) | Kontaminasi % | Bahaya | Potensi daur ulang % | Volume kg/hari |
|---|---:|---:|---:|---:|
| ANORGANIK_DAUR_ULANG (8) | 11.88 | 0.38 | 85.41 | 94.25 |
| B3 (5) | 48.91 | 3.80 | 4.82 | 18.15 |
| ORGANIK (9) | 24.67 | 0.44 | 65.79 | 150.24 |
| RESIDU (8) | 66.59 | 1.62 | 5.92 | 106.58 |

Korelasi Pearson kontaminasi vs potensi daur ulang: **-0.87** (deskriptif).

Temuan ini konsisten dengan pola yang *sengaja dibangun* oleh generator sintetis (mis. anorganik daur ulang cenderung kontaminasi rendah/potensi tinggi; residu/B3 cenderung potensi rendah). Ini **bukan bukti empiris, bukan hubungan kausal, dan bukan dasar kebijakan/standar keselamatan**.

## 7. Analisis sensitivitas bobot (WHAT-IF, baseline tidak diubah)

Baseline resmi (tidak diubah): M1 = Jenis 50 / Kontaminasi 30 / Karakteristik 20; M2 = Bahaya 40 / Potensi 35 / Volume 25; Final = M1 50 / M2 50.

Top 5 baseline: K03-002 (S=67.60), K03-019 (66.23), K03-015 (66.06), K03-014 (65.40), K03-017 (64.24).

| Skenario WHAT-IF | Top 5 (ID, S) | Peringkat berubah | Pergeseran maks | Posisi Top-3 baseline |
|---|---|---:|---:|---|
| A: Final M1 60 / M2 40 | K03-002(74.08), K03-014(71.48), K03-015(71.36), K03-019(71.11), K03-010(69.64) | 22/30 | 4 (K03-004) | K03-002->#1, K03-019->#4, K03-015->#3 |
| B: Final M1 40 / M2 60 | K03-019(61.35), K03-002(61.12), K03-015(60.76), K03-011(60.65), K03-017(59.43) | 16/30 | 3 (K03-010) | K03-002->#2, K03-019->#1, K03-015->#3 |
| C: M1 kontaminasi ditekankan (40/40/20) | K03-002(67.60), K03-015(64.82), K03-011(64.78), K03-014(64.70), K03-019(64.67) | 20/30 | 6 (K03-003) | K03-002->#1, K03-019->#5, K03-015->#2 |
| D: M2 bahaya ditekankan (60/20/20) | K03-015(63.49), K03-019(62.67), K03-010(61.57), K03-017(60.81), K03-002(60.08) | 19/30 | 5 (K03-003) | K03-002->#5, K03-019->#2, K03-015->#1 |

Interpretasi WHAT-IF: ranking sensitif terhadap perubahan bobot (16–22 dari 30 record berubah peringkat pada skenario), tetapi K03-002/K03-015/K03-019 tetap sering muncul di posisi atas. Skenario ini hanya simulasi terpisah untuk memahami sensitivitas; **bobot baseline resmi tetap dipakai**.

## 8. Temuan

1. Dataset utama lolos semua cek integritas struktural: header, 30 record, ID unik, status VALID semua, tanpa missing/invalid/out-of-range/kategori tak dikenal. (PASS)
2. Perhitungan M1/M2/S konsisten dengan formula pada 30 record terskor (inkonsistensi 0). (PASS)
3. Normalisasi COST/BENEFIT dan penanganan `max==min` menghasilkan nilai aman (50.00) tanpa pembagian nol. (PASS)
4. Ada 3 outlier volume menurut IQR; nilainya masih valid (<=500) dan dicatat sebagai sebaran data sintetis.
5. Hubungan antarvariabel (mis. korelasi kontaminasi-potensi -0.87) sesuai pola generator sintetis, bukan temuan empiris.
6. Ranking berubah pada skenario WHAT-IF; ini menunjukkan sensitivitas bobot dan pentingnya menyatakan bobot sebagai asumsi simulasi.

## 9. Keterbatasan

- Data seluruhnya sintetis/fiktif (seed 42); bukan data nyata warga/instansi.
- Bukan bukti empiris, kausal, keselamatan, fairness, diagnosis, atau standar profesional.
- 30 record kecil; statistik deskriptif tidak dapat digeneralisasi.
- Normalisasi min–max bergantung pada dataset/skenario yang sama; skor tidak untuk dibandingkan lintas dataset/kelompok.
- Sensitivitas bobot bersifat WHAT-IF terpisah; bobot baseline tidak diubah.
- Label B3/berbahaya hanya simulasi administratif/klasifikasi pembelajaran; tidak ada instruksi penanganan limbah berbahaya.

## 10. Rekomendasi (tahap berikutnya)

- Pertahankan bobot/formula baseline dari spesifikasi; tampilkan sensitivitas hanya sebagai lampiran WHAT-IF.
- Saat demo/pelaporan, jelaskan eksplisit bahwa hasil adalah simulasi data sintetis.
- Pastikan UI/web (jika dibuat) menandai record non-VALID sebagai tidak dihitung dan tidak memberi instruksi penanganan B3.
- Jika ada workbook/data dictionary resmi dosen, cocokkan ulang definisi kategori/rentang sebelum finalisasi.

## 11. Status bukti

- Validasi struktur/integritas: **PASS** (log `docs/logs/stage11_validation.log`).
- Statistik deskriptif: **PASS** (dihasilkan dan dicatat dari run aktual).
- Sensitivitas WHAT-IF: **PASS** (dihasilkan dan dicatat; baseline tidak diubah).
- Build/test aplikasi C++17: **NOT RUN** pada tahap ini (tidak ada perubahan source aplikasi; bukti build/test terakhir ada di tahap 10).
- Demo web/parity: **NOT RUN** (folder `web/` belum ada). 
