# TEST_PARITY.md — Parity C++17 vs Demo Web JS (K03)

Tanggal uji: 2026-12-14  
Lingkungan: GitHub Codespaces (Linux), `g++` C++17, Node `v24.22.2`.

## Tujuan
Memverifikasi bahwa logika demo web statis (`web/app.js`, juga disalin ke `docs/app.js`) mencerminkan spesifikasi/hasil implementasi C++17 untuk perhitungan M1/M2/S, ranking, pencarian, dan klasifikasi status.

## Catatan penting (jujur)
- GitHub Pages/browser menjalankan **JavaScript statis**, bukan binary C++17. Ini parity logika/rumus, bukan eksekusi biner C++ di browser.
- Demo web hanya antarmuka uji data sintetis. Label B3/berbahaya adalah simulasi administratif; **tidak ada instruksi penanganan limbah berbahaya**.

## Perintah bukti (aktual)

| Bukti | Perintah | Hasil | Log |
|---|---|---|---|
| Build parity C++ | `g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tests/parity_check.cpp src/model.cpp src/validation.cpp src/linked_list.cpp src/csv_loader.cpp src/activity_stack.cpp src/algorithms.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/scoring.cpp -o /tmp/opencode/parity_check` | PASS (exit 0) | `docs/logs/stage12_parity_cpp.log` |
| Run parity C++ | `/tmp/opencode/parity_check` | PASS (exit 0) | `docs/logs/stage12_parity_cpp.log` |
| Run parity JS | `node - <<'NODE' ... require('./web/app.js') ... NODE` | PASS (exit 0) | `docs/logs/stage12_parity_js.log` |

## Test vector (minimal 5 + kasus status)

Semua nilai numerik dibandingkan pada pembulatan tampilan 2 desimal (sama dengan spesifikasi). Nilai C++ dan JS identik.

### Vector 1 — K03-001 (ANORGANIK_DAUR_ULANG, kontaminasi rendah)
- Input: kontaminasi 2.00%, karakteristik DAPAT_DIDAUR_ULANG, bahaya 0, potensi 95.00%, volume 15.00 kg/hari.
- Expected (C++): M1=82.90, M2=33.95, S=58.43, VALID.
- Actual C++: M1=82.90, M2=33.95, S=58.43, VALID. **PASS**
- Actual JS: M1=82.90, M2=33.95, S=58.43, VALID. **PASS**

### Vector 2 — K03-002 (ORGANIK, batas bawah kontaminasi / atas potensi)
- Input: kontaminasi 0.00%, MUDAH_TERURAI, bahaya 0, potensi 100.00%, volume 5.00 kg/hari.
- Expected (C++): M1=100.00, M2=35.20, S=67.60, VALID.
- Actual C++: M1=100.00, M2=35.20, S=67.60, VALID. **PASS**
- Actual JS: M1=100.00, M2=35.20, S=67.60, VALID. **PASS**

### Vector 3 — K03-003 (RESIDU, kontaminasi maks / volume maks)
- Input: kontaminasi 100.00%, RESIDU, bahaya 2, potensi 0.00%, volume 500.00 kg/hari.
- Expected (C++): M1=18.50, M2=45.00, S=31.75, VALID.
- Actual C++: M1=18.50, M2=45.00, S=31.75, VALID. **PASS**
- Actual JS: M1=18.50, M2=45.00, S=31.75, VALID. **PASS**

### Vector 4 — K03-004 (B3, bahaya maks / volume min) — label simulasi saja
- Input: kontaminasi 70.00%, BERBAHAYA, bahaya 4, potensi 0.00%, volume 1.00 kg/hari.
- Expected (C++): M1=9.00, M2=40.00, S=24.50, VALID.
- Actual C++: M1=9.00, M2=40.00, S=24.50, VALID. **PASS**
- Actual JS: M1=9.00, M2=40.00, S=24.50, VALID. **PASS**

### Vector 5 — K03-009 (RESIDU, skor rendah)
- Input (dataset): RESIDU, kontaminasi 72.13%, RESIDU, bahaya 1, potensi 3.22%, volume 48.24 kg/hari.
- Expected (C++): M1=28.36, M2=13.37, S=20.86, VALID.
- Actual C++: M1=28.36, M2=13.37, S=20.86, VALID. **PASS**
- Actual JS: M1=28.36, M2=13.37, S=20.86, VALID. **PASS**

### Vector 6 (tambahan) — K03-014 (ORGANIK, skor tinggi)
- Input (dataset): ORGANIK, kontaminasi 14.04%, MUDAH_TERURAI, bahaya 0, potensi 56.06%, volume 308.15 kg/hari.
- Expected (C++): M1=95.79, M2=35.01, S=65.40, VALID.
- Actual C++: M1=95.79, M2=35.01, S=65.40, VALID. **PASS**
- Actual JS: M1=95.79, M2=35.01, S=65.40, VALID. **PASS**

## Parity ranking (Selection Sort, tie-break S desc, M1 desc, ID asc)

| Cek | C++ | JS | Status |
|---|---|---|---|
| Jumlah ranked (VALID) | 30 | 30 | PASS |
| Rank #1 | K03-002, S=67.60, M1=100.00 | K03-002, S=67.60, M1=100.00 | PASS |
| Rank #2 | K03-019, S=66.23, M1=90.64 | K03-019, S=66.23, M1=90.64 | PASS |
| Rank #3 | K03-015, S=66.06, M1=92.56 | K03-015, S=66.06, M1=92.56 | PASS |
| Rank terakhir (#30) | K03-009, S=20.86, M1=28.36 | K03-009, S=20.86, M1=28.36 | PASS |

## Parity pencarian (Linear Search)

| Cek | C++ | JS | Status |
|---|---|---|---|
| Cari ID `K03-002` | K03-002 | K03-002 | PASS |
| Cari ID `K03-999` (tidak ada) | NOT_FOUND | NOT_FOUND | PASS |
| Cari jenis `B3` (match pertama) | K03-004 | K03-004 | PASS |
| Cari jenis `XYZ` (tidak ada) | NOT_FOUND | NOT_FOUND | PASS |

## Parity status DATA_INCOMPLETE / INVALID

| Kasus | Input bermasalah | C++ status | JS status | Status parity |
|---|---|---|---|---|
| Kosong | `jenis_sampah=""` | DATA_INCOMPLETE (`jenis_sampah kosong`) | DATA_INCOMPLETE (`jenis_sampah kosong`) | PASS |
| Kategori tak dikenal | `jenis_sampah="SAMPAH_CAMPUR"` | INVALID (`jenis_sampah tidak dikenal`) | INVALID (`jenis_sampah tidak dikenal`) | PASS |
| Out of range | `kontaminasi=-1` | INVALID (`kontaminasi_persen di luar rentang`) | INVALID (`kontaminasi_persen di luar rentang`) | PASS |
| Out of range | `tingkat_bahaya=5` | INVALID (`tingkat_bahaya di luar rentang`) | INVALID (`tingkat_bahaya di luar rentang`) | PASS |
| Kosong numerik | `potensi_daur_ulang_persen=""` | DATA_INCOMPLETE (`potensi_daur_ulang_persen kosong`) | DATA_INCOMPLETE (`potensi_daur_ulang_persen kosong`) | PASS |

## Hasil
- **Parity numerik/status/ranking/pencarian untuk vektor yang diuji: PASS** (berdasarkan log aktual di atas).
- Ini tidak mengklaim parity untuk semua kemungkinan input di luar vektor/tes yang dijalankan; cakupan penuh mengikuti test C++ (`make test`) dan pengujian tahap 10/11.
