# Laporan Teknis — K03 Pengelolaan dan Pemilahan Sampah

**Kelompok:** K03  
**Studi kasus:** Pengelolaan dan Pemilahan Sampah  
**Implementasi utama:** C++17 console (`src/`), compiler `g++`  
**Demo:** web statis HTML/CSS/JavaScript (`web/`, salinan `docs/`)  
**Tanggal laporan:** 2026-12-14

> Laporan ini merangkum hasil Praktik 01–12. Seluruh data **sintetis/fiktif** (seed 42). Formula dan
> bobot adalah rancangan simulasi UAS, bukan kebijakan resmi/standar keselamatan/bukti empiris.
> Label B3/berbahaya hanya label administratif simulasi; tidak ada instruksi penanganan limbah
> berbahaya.

## 1. Ringkasan eksekutif

Aplikasi mengelola tepat **30 record sampah sintetis** di dalam singly linked list manual. Setiap
record divalidasi menjadi `VALID`, `DATA_INCOMPLETE`, atau `INVALID`. Hanya record `VALID` yang
dihitung dalam modul **M1** (jenis, kontaminasi, karakteristik) dan **M2** (bahaya, potensi daur
ulang, volume), lalu memperoleh skor akhir `S = 0.50×M1 + 0.50×M2`. Ranking final memakai
**Selection Sort manual** dengan tie-break `S` desc → `M1` desc → `ID` asc. Enam materi RPS
diterapkan secara nyata: sorting manual, searching manual, pointer, linked list manual, Stack LIFO
manual, dan Call Stack melalui pemanggilan fungsi bertingkat.

Hasil akhir yang benar-benar dijalankan:

- Clean build C++17: **PASS**, tanpa warning.
- `make test`: **340 PASS, 0 FAIL** pada 6 binary test.
- `make test-asan`: **340 PASS, 0 FAIL**, tanpa laporan ASan/UBSan.
- Validasi dataset: **PASS** (30 record, 30 ID unik, semua `VALID`).
- E2E CLI: **PASS** (skor, ranking, pencarian, pointer, stack, save/load, undo).
- Parity web vs C++: **PASS**, 11 vector identik (`TEST_PARITY.md`).
- Uji UI web di browser: **NOT RUN** (tidak ada browser headless di Codespace).
- Publikasi GitHub Pages: **NOT VERIFIED** (menunggu persetujuan eksplisit).

## 2. Masalah dan kebutuhan

### 2.1 Masalah

Pengelolaan sampah memerlukan klasifikasi dan prioritas administratif yang konsisten. Data lapangan
dapat kosong, tidak diketahui, atau di luar rentang, sehingga tidak boleh langsung dianggap bernilai
nol. Studi kasus mensimulasikan 30 record fiktif untuk:

1. Menentukan status kualitas record.
2. Menghitung skor kelayakan pemilahan (M1) dan prioritas penanganan (M2).
3. Menghasilkan ranking yang hanya memuat data valid.
4. Menyediakan operasi CRUD, pencarian, penyimpanan, dan riwayat aktivitas.

### 2.2 Kebutuhan fungsional

| Kode | Kebutuhan |
|---|---|
| FR-01 | Memuat dataset sintetis tepat 30 record; menolak file rusak tanpa mengubah data aktif. |
| FR-02 | CRUD record dengan ID unik dan validasi status. |
| FR-03 | Menampilkan record beserta status/alasan dan skor bila tersedia. |
| FR-04 | Menghitung M1, M2, dan S dengan bobot tetap dari spesifikasi. |
| FR-05 | Menampilkan ranking final hanya untuk record `VALID` terskor. |
| FR-06 | Mencari record berdasarkan ID dan jenis sampah secara manual. |
| FR-07 | Menampilkan riwayat aktivitas LIFO dan undo. |
| FR-08 | Menyimpan CSV secara atomic dan memuat secara transactional. |
| FR-09 | Menampilkan peta pointer linked list dan trace Call Stack runtime. |
| FR-10 | Menyediakan demo web statis dengan logika dan hasil yang sama. |

### 2.3 Kebutuhan nonfungsional

- **Kebenaran**: formula, bobot, status, dan tie-break tidak diubah dari `PROJECT_SPEC.md`.
- **Keterbacaan**: modul C++17 terpisah per tanggung jawab; tanpa algoritma STL pengganti.
- **Keamanan memori**: diuji dengan AddressSanitizer dan UndefinedBehaviorSanitizer.
- **Reproduksibilitas**: generator C++17 dengan `std::mt19937` dan seed 42.
- **Portabilitas**: standard library C++17, tanpa dependency eksternal.
- **Biaya**: full online/free-tier; tanpa layanan berbayar, token, atau API key.
- **Kejujuran**: status `PASS`/`FAIL`/`NOT RUN` berdasarkan log aktual.

## 3. Desain IPO dan flowchart

### 3.1 IPO keseluruhan

| Komponen | Isi |
|---|---|
| **Input** | Dataset CSV 30 record; input menu CRUD; path simpan/muat; pilihan menu. |
| **Process** | Validasi status → CRUD linked list → hitung M1/M2 → hitung S → ranking Selection Sort → pencarian Linear Search → Stack riwayat/undo → save/load. |
| **Output** | Tabel record + status/alasan; skor indikator; M1, M2, S; ranking dan record eksklusi; trace Call Stack; peta pointer; log aktivitas; file CSV. |

### 3.2 IPO modul M1

| Komponen | Isi |
|---|---|
| Input | `jenis_sampah`, `kontaminasi_persen`, `karakteristik_material`, status record, rentang kontaminasi dataset. |
| Process | Mapping kategori → normalisasi COST kontaminasi → agregasi bobot 50/30/20. |
| Output | `skorJenis`, `skorKontaminasi`, `skorKarakteristik`, `m1`, flag `m1Calculated`. |

### 3.3 IPO modul M2

| Komponen | Isi |
|---|---|
| Input | `tingkat_bahaya`, `potensi_daur_ulang_persen`, `volume_kg_per_hari`, status record, rentang potensi/volume dataset. |
| Process | Ordinal bahaya → normalisasi BENEFIT potensi → normalisasi URGENCY volume → agregasi bobot 40/35/25. |
| Output | `skorBahaya`, `skorDaurUlang`, `skorVolume`, `m2`, flag `m2Calculated`. |

### 3.4 Flowchart alur utama

```mermaid
flowchart TD
    A([Mulai]) --> B[Muat data/dataset_synthetic.csv strict 30 VALID]
    B --> C{Menu 0-14}
    C -->|1| D[Tampilkan record + status/skor]
    C -->|2/3/4| E[Input raw record]
    E --> F[classifyRecord]
    F --> G{storable?}
    G -->|Tidak| H[Tolak: parse gagal / ID kosong]
    G -->|Ya| I[Append/Update/Delete linked list]
    I --> J[Catat aktivitas ke Stack LIFO]
    C -->|5| K[calculateAllScores]
    K --> L[Validasi status + hitung M1]
    L --> M[Hitung M2]
    M --> N[Hitung S = 0.50M1 + 0.50M2]
    C -->|6| O[calculateAllScores + buildRanking]
    O --> P[Selection Sort manual + tie-break]
    P --> Q[Tampilkan ranking + trace Call Stack]
    C -->|7/8| R[Linear Search ID/jenis]
    C -->|9/14| S[Riwayat/undo Stack LIFO]
    C -->|10/11| T[Load transactional / Save atomic]
    C -->|12/13| U[Jumlah record / peta pointer]
    C -->|0| V([Selesai])
    D --> C
    H --> C
    J --> C
    N --> C
    Q --> C
    R --> C
    S --> C
    T --> C
    U --> C
```

### 3.5 Flowchart keputusan status

```mermaid
flowchart TD
    A([Raw record]) --> B{ID kosong/tidak diketahui?}
    B -->|Ya| C[storable=false; DATA_INCOMPLETE]
    B -->|Tidak| D{Field wajib kosong?}
    D -->|Ya| E[DATA_INCOMPLETE]
    D -->|Tidak| F{Nilai di luar rentang atau kategori tak dikenal?}
    F -->|Ya| G[INVALID]
    F -->|Tidak| H{Numerik gagal diparse?}
    H -->|Ya| I[storable=false; INVALID/tolak]
    H -->|Tidak| J[VALID]
```

### 3.6 Pseudocode inti

```text
PROCEDURE calculateAllScores(list)
    reset semua skor dan flag
    hitung min/max kontaminasi, potensi, volume dari record VALID yang dapat diskor
    FOR setiap record VALID
        IF input M1 lengkap THEN m1 <- 0.50*jenis + 0.30*cost(kontaminasi) + 0.20*karakteristik
        ELSE ubah status menjadi DATA_INCOMPLETE/INVALID dan catat alasan
        IF input M2 lengkap THEN m2 <- 0.40*(bahaya*25) + 0.35*benefit(potensi) + 0.25*benefit(volume)
        ELSE ubah status dan catat alasan
    FOR setiap record VALID dengan M1 dan M2 lengkap
        S <- 0.50*m1 + 0.50*m2
        scored <- true
    RETURN ringkasan hitungan/rentang/kesalahan pertama

PROCEDURE selectionSortByPriority(list)
    FOR i dari head sampai sebelum tail
        best <- i
        FOR j dari i+1 sampai tail
            IF priorityComesBefore(j, best) THEN best <- j
        IF best != i THEN tukar seluruh Candidate(i, best)
    RETURN list

FUNCTION priorityComesBefore(a, b)
    IF a.S != b.S THEN RETURN a.S > b.S
    IF a.M1 != b.M1 THEN RETURN a.M1 > b.M1
    RETURN a.ID < b.ID

FUNCTION linearSearchById(list, id)
    FOR setiap node dari head
        IF node.ID == id THEN RETURN node
    RETURN null
```

## 4. Struktur data

| Struktur | Lokasi | Peran |
|---|---|---|
| `Candidate` | `src/model.hpp` | Satu record: field mentah opsional, status, alasan, skor indikator, M1/M2/S, flag hitung. |
| `RecordStatus` | `src/model.hpp` | Enum `VALID`, `DATA_INCOMPLETE`, `INVALID`. |
| `Node` | `src/linked_list.hpp` | `Candidate data` + `Node* next`. |
| `CandidateList` | `src/linked_list.hpp` | Singly linked list manual dengan `head_`, `tail_`, `count_`; CRUD, traverse, move, swap. |
| `Activity` / `ActivityKind` | `src/activity_stack.hpp` | Entri riwayat: jenis aksi, detail, snapshot sebelum/sesudah. |
| `ActivityStack` | `src/activity_stack.hpp` | Stack LIFO manual berbasis array tetap 100 entri; push/pop/peek/fromTop. |
| `RawRecord` | `src/validation.hpp` | Field string mentah sebelum parsing/validasi. |
| `M1Result`, `M2Result`, `ScoringBatchResult` | `src/m1.hpp`, `src/m2.hpp`, `src/scoring.hpp` | Hasil per record dan ringkasan batch. |

Field numerik memakai `std::optional` agar data kosong menjadi `DATA_INCOMPLETE`, **bukan 0**.
`Candidate` juga menyimpan flag `m1Calculated`, `m2Calculated`, dan `scored` agar ranking tidak
memakai skor yang belum lengkap.

Pointer dipakai nyata pada `Node* next`, `head`, `tail`, traversal, pencarian, penyisipan,
penghapusan, dan penukaran node. Menu 13 menampilkan alamat `head`, setiap `Node*`, dan `next`
sebagai bukti visual.

## 5. Formula M1, M2, dan skor akhir

### 5.1 M1 — kelayakan pemilahan

| Indikator | Bobot | Satuan | Arah | Rubrik |
|---|---:|---|---|---|
| Jenis sampah | 50% | kategori | CATEGORY | ORGANIK=100; ANORGANIK_DAUR_ULANG=75; RESIDU=25; B3=0 |
| Kontaminasi | 30% | % | COST | `100×(max−x)/(max−min)` |
| Karakteristik material | 20% | kategori | CATEGORY | MUDAH_TERURAI=100; DAPAT_DIDAUR_ULANG=80; RESIDU=30; BERBAHAYA=0 |

`M1 = 0.50×skorJenis + 0.30×skorKontaminasi + 0.20×skorKarakteristik`

### 5.2 M2 — prioritas penanganan

| Indikator | Bobot | Satuan | Arah | Rubrik |
|---|---:|---|---|---|
| Tingkat bahaya | 40% | level 0–4 | URGENCY | 0→0; 1→25; 2→50; 3→75; 4→100 |
| Potensi daur ulang | 35% | % | BENEFIT | `100×(x−min)/(max−min)` |
| Volume sampah | 25% | kg/hari | URGENCY | `100×(x−min)/(max−min)` |

`M2 = 0.40×skorBahaya + 0.35×skorPotensi + 0.25×skorVolume`

### 5.3 Skor akhir dan ranking

`S = 0.50×M1 + 0.50×M2`

Aturan:

- Min–maks dihitung dari record `VALID` dalam dataset/skenario yang sama.
- Jika `max == min`, skor indikator = **50**.
- Tidak ada pembulatan sebelum agregasi; tampilan memakai 2 desimal.
- Hanya `VALID` dengan M1 dan M2 lengkap yang mendapat `S` dan masuk ranking.
- Tie-break: `S` menurun → `M1` menurun → `ID` menaik.
- Record `DATA_INCOMPLETE`/`INVALID` ditampilkan beserta alasan, tetapi tidak diberi skor default.

Contoh nilai dataset (hasil aktual):

| ID | M1 | M2 | S |
|---|---:|---:|---:|
| K03-001 | 82.90 | 33.95 | 58.43 |
| K03-002 | 100.00 | 35.20 | 67.60 |
| K03-003 | 18.50 | 45.00 | 31.75 |
| K03-004 | 9.00 | 40.00 | 24.50 |

Peringkat 1 dataset: **K03-002** (`S=67.60`); peringkat 30: **K03-009** (`S=20.86`).

## 6. Generator data sintetis

- Lokasi: `tools/generate_data.cpp`; output `data/dataset_synthetic.csv`.
- RNG: `std::mt19937`, seed default **42**, distribusi kondisional per kategori.
- Tepat **30 record**, ID `K03-001`–`K03-030`, metadata `data_origin=SYNTHETIC`, `seed=42`.
- Rentang: kontaminasi 0–100%; bahaya 0–4; potensi daur ulang 0–100%; volume 1–500 kg/hari.
- Profil per kategori: organik, anorganik daur ulang, residu, dan B3 memiliki kecenderungan
  kontaminasi/bahaya/potensi/volume yang berbeda.
- Edge case sah: `K03-001` (anorganik kontaminasi rendah), `K03-002` (kontaminasi 0, potensi 100),
  `K03-003` (kontaminasi 100, volume 500), `K03-004` (bahaya 4, volume 1).
- Reproduksibilitas: dua kali generate menghasilkan SHA-256 identik pada lingkungan ini.
- Dataset utama sengaja seluruhnya `VALID`; fixture `DATA_INCOMPLETE`/`INVALID` dipisahkan untuk
  pengujian (`tests/fixtures/`, `docs/logs/stage10_invalid_cases.log`).

## 7. Enam materi RPS

Ringkasan di bawah; pemetaan rinci ada di `docs/rps_mapping.md`.

| Materi | Implementasi | Bukti |
|---|---|---|
| Sorting manual | `selectionSortByPriority` di `src/algorithms.cpp`; menukar seluruh `Candidate`. | `tests/test_algorithms.cpp`; ranking E2E. |
| Searching manual | `linearSearchById` dan `linearSearchByJenis`. | Test pencarian; menu 7/8 E2E. |
| Pointer | `Node* next`, `head`, `tail`, traversal, update/delete. | Menu 13 peta pointer; ASan. |
| Linked List manual | `CandidateList` singly linked list dengan CRUD, move, swap, clear. | `tests/test_linked_list.cpp` (84 pemeriksaan). |
| Stack LIFO manual | `ActivityStack` array tetap 100, push/pop/peek/fromTop. | `tests/test_stack_csv.cpp`; menu 9/14 E2E. |
| Call Stack | `showRanking → buildRanking → selectionSortByPriority` dengan trace `[CALL]`/`[RETURN]`. | Menu 6 E2E; `docs/logs/stage05_ranking_trace.log`. |

Tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` pada `src/` dan `tests/`.
`tools/validate_dataset.cpp` memakai `std::sort` hanya untuk statistik/median/sensitivitas WHAT-IF,
bukan untuk menggantikan algoritma wajib aplikasi (audit: `docs/final_audit.md`).

## 8. Implementasi

| Modul | Tanggung jawab |
|---|---|
| `src/main.cpp` | Menu console, input, orkestrasi CRUD/skor/ranking/stack/save-load. |
| `src/model.*` | `Candidate`, status, whitelist kategori. |
| `src/validation.*` | Parsing ketat, token missing, klasifikasi status, alasan. |
| `src/linked_list.*` | Singly linked list manual, ID unik, CRUD, traversal. |
| `src/csv_loader.*` | Parser CSV ber-quoting, load transactional, save atomic. |
| `src/m1.*` | Mapping, normalisasi COST, batch M1. |
| `src/m2.*` | Ordinal bahaya, normalisasi BENEFIT/URGENCY, batch M2. |
| `src/scoring.*` | Eligibility dan `S = 0.50×M1 + 0.50×M2`. |
| `src/algorithms.*` | Selection Sort dan Linear Search manual. |
| `src/ranking.*` | Ranking final dan trace Call Stack. |
| `src/activity_stack.*` | Stack LIFO manual untuk riwayat/undo. |
| `web/app.js` | Logika parity JS: validasi, M1/M2/S, ranking, pencarian, CRUD demo. |

Kebijakan file:

- Load awal ketat: tepat 30 record dan seluruhnya `VALID`.
- Load manual transactional: data aktif hanya diganti setelah semua baris valid.
- Save atomic: tulis file sementara lalu rename; menolak list kosong/non-`VALID`.
- Riwayat aktivitas mencatat TAMBAH, UBAH, HAPUS, MUAT, SIMPAN; undo memakai entri teratas.

## 9. Pengujian

### 9.1 Hasil aktual tahap 12

| Perintah | Hasil |
|---|---|
| `make clean && make build` | Exit 0, tanpa warning. **PASS**. |
| `make clean && make test` | 6 binary; **340 PASS, 0 FAIL**. **PASS**. |
| `make test-asan` | 6 binary; **340 PASS, 0 FAIL**; tanpa laporan ASan/UBSan. **PASS**. |
| Validator dataset | Semua cek utama **PASS**; 30 record, 30 ID unik, 0 invalid. **PASS**. |
| E2E CLI | Skor 30/30, ranking+trace, cari ID/jenis, pointer, stack, save 30, load 30, undo. **PASS**. |
| `node --check web/app.js` | Exit 0. **PASS**. |
| `node tools/check_web_ids.js` | 15 ID, 0 missing, 0 external asset. **PASS**. |
| Parity C++ vs web | 11 vector, `diff` kosong. **PASS**. |
| UI web di browser | Tidak ada browser headless. **NOT RUN**. |

Log: `docs/logs/stage12_final_build.log`, `stage12_final_test.log`,
`stage12_final_asan.log`, `stage12_validation.log`, `stage12_e2e_cli.log`,
`stage12_web_check.log`, `stage12_parity_cpp.log`, `stage12_parity_web.log`.

### 9.2 Cakupan test

- Linked list: kosong, satu, banyak, duplikat, update, hapus head/tengah/tail, clear, move, swap.
- Validasi: kosong → `DATA_INCOMPLETE`; di luar rentang/kategori tak dikenal → `INVALID`; parse
  gagal dan ID kosong → tidak `storable`.
- M1: mapping kategori, batas COST, `max == min`, presisi, status, kategori tak dikenal.
- M2: ordinal bahaya, batas BENEFIT, `max == min`, NaN/inf, field kosong, status.
- Skor akhir: eligibility, eksklusi non-`VALID`, alasan eksklusi, list kosong, dataset.
- Stack: LIFO, overflow 101, underflow, clear.
- CSV: round-trip, escaping koma/kutip/newline, atomic save, seluruh kasus error load.
- Algoritma: sort, tie-break, search ID/jenis, urutan trace Call Stack.
- E2E: menu valid/invalid, list kosong, EOF, save/load, undo.

## 10. Validasi data dan statistik

Ringkasan `docs/validation_report.md`:

- Dataset: header benar, 30 record, 30 ID unik, semua `VALID`, tanpa out-of-range/kategori asing.
- Statistik deskriptif kontaminasi/bahaya/potensi/volume dan skor M1/M2/S dihasilkan.
- Normalisasi COST/BENEFIT sesuai contoh; `max == min` = 50; tanpa pembagian nol.
- Ada 3 outlier volume menurut IQR; masih dalam batas valid dan dicatat sebagai sebaran sintetis.
- Korelasi kontaminasi–potensi sekitar −0.87; hanya pola generator sintetis, bukan kausalitas.
- Sensitivitas WHAT-IF (4 skenario) mengubah 16–22 dari 30 peringkat; **bobot baseline tidak
  diubah**.

## 11. Keterbatasan

1. Data sintetis 30 record; tidak dapat digeneralisasi ke populasi nyata.
2. Bukan bukti empiris, kausal, keselamatan, fairness, diagnosis, atau kebijakan resmi.
3. Normalisasi min–maks bergantung pada dataset/skenario; skor tidak untuk dibandingkan lintas
   dataset/kelompok.
4. Save selalu menulis metadata `seed=42`; seed asal tidak disimpan per record.
5. Load manual menerima jumlah record berapa pun selama semua `VALID`; aturan tepat 30 hanya untuk
   dataset awal.
6. Riwayat aktivitas hanya hidup selama proses berjalan (belum dipersistenkan).
7. `statusReason` lama pada record yang berhasil diskor tidak dibersihkan otomatis; tidak
   berdampak pada dataset all-`VALID`.
8. Token `UNKNOWN` diperlakukan sebagai *missing* → `DATA_INCOMPLETE`, bukan kategori tak dikenal.
9. Demo web adalah UI statis; bukan eksekusi binary C++17 dan tidak memiliki backend.
10. Uji UI web di browser belum dijalankan pada lingkungan ini; yang terbukti adalah sintaks,
    kelengkapan DOM, dan parity logika via Node.
11. Render Mermaid belum diverifikasi dengan `mmdc` (tidak tersedia); struktur dasar diperiksa.
12. GitHub Pages belum aktif/terverifikasi karena persetujuan publikasi belum diberikan.

## 12. Kesimpulan

Seluruh kebutuhan inti Praktik 01–12 telah diimplementasikan dan diuji secara lokal:

- C++17 console dengan linked list, pointer, sorting/searching manual, Stack LIFO, Call Stack.
- Validasi status dan perhitungan M1/M2/S sesuai spesifikasi, tanpa pembulatan sebelum agregasi.
- Ranking hanya `VALID`, dengan tie-break deterministik.
- CRUD, pencarian, save/load transactional/atomic, riwayat/undo, dan peta pointer berfungsi.
- 340 pemeriksaan otomatis PASS, sanitizer bersih, validator dataset PASS, E2E PASS.
- Demo web statis tersedia dan parity 11 vector terhadap C++ PASS.
- Audit secret bersih; tidak ada dependency/layanan berbayar.
- Publikasi GitHub Pages masih **NOT VERIFIED** dan menunggu persetujuan eksplisit pemilik
  repository; tidak ada URL yang dikarang.

## 13. Rujukan file

- `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md`
- `docs/design.md`, `docs/data_dictionary.md`
- `docs/m1_method.md`, `docs/m2_method.md`, `docs/final_scoring.md`
- `docs/stack_filehandling.md`, `docs/algorithm_notes.md`
- `docs/test_plan.md`, `docs/validation_report.md`
- `docs/logs/`, `TEST_PARITY.md`, `docs/final_audit.md`
