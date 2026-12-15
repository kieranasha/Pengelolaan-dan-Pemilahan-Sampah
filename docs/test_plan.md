# Test Plan & Hasil Pengujian — Tahap 10 (K03)

Tanggal eksekusi: 2026-12-14  
Lingkungan: GitHub Codespaces (Linux), `g++ (Ubuntu)`, C++17.  
Lingkup: pengujian fungsional/algoritma aplikasi console C++17 + pemeriksaan dataset sintetis.  
Catatan: pada tahap 10 folder `web/` belum ada; demo web dan parity dikerjakan pada tahap 12 dan
hasil akhirnya dicatat di `TEST_PARITY.md` (11/11 vector identik; uji UI browser **NOT RUN** karena
tidak ada browser headless).

## Ringkasan bukti

| Bukti | Perintah | Hasil |
|---|---|---|
| Clean build | `make clean && make build` | PASS (exit 0, tanpa warning). Log: `docs/logs/stage10_clean_build.log`. |
| Unit/integration tests | `make clean && make test` | PASS (6 binary, total **340 PASS, 0 FAIL**). Log: `docs/logs/stage10_tests.log`. |
| ASan+UBSan | `make clean && make test-asan` | PASS (6 binary, total **340 PASS, 0 FAIL**, tanpa laporan sanitizer). Log: `docs/logs/stage10_asan.log`. |
| E2E CLI normal | `python3 /tmp/opencode/run_e2e.py` (skenario 1) | PASS (exit 0). Log: `docs/logs/stage10_e2e_cli.log`. |
| E2E CLI list kosong/missing file | `python3 /tmp/opencode/run_e2e.py` (skenario 2) | PASS (exit 0). Log: `docs/logs/stage10_empty_cli.log`. |
| E2E CLI EOF saat input tambah | `python3 /tmp/opencode/run_e2e.py` (skenario 3) | PASS (exit 0, keluar bersih). Log: `docs/logs/stage10_eof_cli.log`. |
| Pemeriksaan dataset 30 record | `g++ ... /tmp/opencode/stage10_checks.cpp ... && /tmp/opencode/stage10_checks` | PASS. Log: `docs/logs/stage10_dataset_checks.log`. |
| Kasus invalid/incomplete tambahan | `g++ ... /tmp/opencode/stage10_invalid_cases.cpp ...` | PASS. Log: `docs/logs/stage10_invalid_cases.log`. |
| Kasus tie/duplikat/save/load error | `g++ ... /tmp/opencode/stage10_extra2.cpp ...` | PASS. Log: `docs/logs/stage10_extra_cases.log`. |

## Test plan (hasil aktual)

Status: **PASS** = dijalankan dan sesuai harapan; **FAIL** = dijalankan tapi tidak sesuai; **NOT RUN** = belum dijalankan.

| ID | Tujuan | Prasyarat | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|---|
| TC-BUILD-01 | Clean build C++17 dengan warning ketat | `g++`, Makefile | `make clean && make build` | Build sukses, tanpa warning/error | Exit 0, binary `app` terbangun | PASS |
| TC-TEST-01 | Regresi otomatis seluruh modul | Build test tersedia | `make clean && make test` | Semua test lulus | 6 binary: 84+25+52+55+41+83 = **340 PASS, 0 FAIL** | PASS |
| TC-ASAN-01 | Deteksi memory/UB error | Toolchain sanitizers | `make clean && make test-asan` | Semua test lulus tanpa laporan ASan/UBSan | **340 PASS, 0 FAIL**, tanpa laporan sanitizer | PASS |
| TC-DATA-01 | Dataset tepat 30 record sintetis | `data/dataset_synthetic.csv` ada | Load dataset via loader (`expectedCount=30`) | 30 record termuat, semua VALID | `LOAD_OK count=30 recordsLoaded=30`, `VALID=30` | PASS |
| TC-DATA-02 | ID unik | Dataset termuat | Cek set ID semua node | 30 ID unik, tidak ada duplikat | `UNIQUE_IDS=30 DUP=NO` | PASS |
| TC-DATA-03 | Cakupan kategori/rentang | Dataset termuat | Inspeksi nilai | Semua kategori hadir; nilai dalam rentang | Jenis: 4 kategori (ORGANIK, ANORGANIK_DAUR_ULANG, RESIDU, B3). Karakteristik: 4 kategori. Kontaminasi 0–100, Bahaya 0–4, Potensi 0–100, Volume 1–500 | PASS |
| TC-CRUD-01 | Tambah record valid | App berjalan | Menu 2, input TST-001 valid | Record ditambah, count bertambah | E2E: `Record berhasil ditambahkan: TST-001`; tampil/count memuat record | PASS |
| TC-CRUD-02 | Cari ID ditemukan/tidak ditemukan | Data ada | Menu 7 `TST-001`, lalu `TIDAKADA` | Ditemukan menampilkan record; tidak ditemukan pesan jelas | E2E: TST-001 ditemukan; `TIDAKADA` -> "ID tidak ditemukan" | PASS |
| TC-CRUD-03 | Ubah record | TST-001 ada | Menu 3 ubah TST-001 (kontaminasi 100, bahaya 4, potensi 100) | Data berubah | E2E: "Record berhasil diubah"; cari menampilkan nilai baru | PASS |
| TC-CRUD-04 | Hapus record + konfirmasi | TST-001 ada | Menu 4 `TST-001` lalu `y` | Record terhapus | E2E: "Record berhasil dihapus: TST-001"; cari setelah hapus tidak ditemukan | PASS |
| TC-CRUD-05 | Duplikat ID ditolak | List berisi ID | Append/CRUD dengan ID sama | Ditolak, count tidak berubah | Unit test linked list PASS (duplikat ditolak); extra check: `dup append2=0 err=ID duplikat: DUP count=1` | PASS |
| TC-VAL-01 | Input menu nonangka/out-of-range | App berjalan | `abc`, `99` | Pesan error, menu berulang | E2E: "Masukan tidak valid." lalu menu tampil lagi | PASS |
| TC-VAL-02 | ID tidak ditemukan (cari/hapus/ubah) | App/list | Cari/hapus/ubah ID tidak ada | Pesan tidak ditemukan, tanpa crash | Unit tests + E2E: pesan tidak ditemukan | PASS |
| TC-VAL-03 | Field kosong => DATA_INCOMPLETE | Fixture/case | 5 kasus kosong (jenis/karakteristik/bahaya/potensi/volume/kontaminasi) | Status DATA_INCOMPLETE, tidak diskor | `stage10_invalid_cases.log`: semua kasus kosong -> DATA_INCOMPLETE, NOSCORE | PASS |
| TC-VAL-04 | Nilai di luar rentang/kategori tak dikenal => INVALID | Fixture/case | Kontaminasi -1/101, bahaya 5, potensi -1/101, volume 0/-5, jenis/karakteristik tak dikenal | Status INVALID, tidak diskor | `stage10_invalid_cases.log`: semua kasus -> INVALID, NOSCORE | PASS |
| TC-VAL-04b | Token 'UNKNOWN' diperlakukan sebagai missing (desain) | Cek manual validator | `jenis_sampah=UNKNOWN` | Diklasifikasikan DATA_INCOMPLETE (token missing), bukan INVALID kategori | Cek ad-hoc: `status=DATA_INCOMPLETE reason=jenis_sampah kosong` (`/tmp` check; perilaku sesuai `isMissingToken`). Kasus kategori tak dikenal yang benar memakai `SAMPAH_CAMPUR` (TC-VAL-04). | PASS |
| TC-VAL-05 | Duplikat/format CSV rusak saat load | Fixture | `parse_error.csv`, `duplicate_id.csv`, header/kolom/quote buruk | Load gagal dengan nomor baris; data lama tetap utuh | Unit tests loader PASS; extra: badcols line 2 "jumlah field 4"; bad quote/header tests PASS | PASS |
| TC-SCORE-01 | Perhitungan M1/M2/S benar (nilai kunci) | Dataset 30 | Hitung semua skor | Nilai sesuai formula/rubrik | K03-001 M1=82.90 M2=33.95 S=58.43; K03-002 100.00/35.20/67.60; K03-003 18.50/45.00/31.75; K03-004 9.00/40.00/24.50 | PASS |
| TC-SCORE-02 | Normalisasi COST/BENEFIT/URGENCY & max==min | Unit tests | Kontaminasi 0/100/50/25, potensi/volume min/max/sama | COST/BENEFIT sesuai; max==min => 50 | test_m1/test_m2/test_scoring: semua kasus PASS (termasuk COST 75 untuk 25 pada 0..100; max==min=50) | PASS |
| TC-SCORE-03 | Agregasi sebelum pembulatan; tampilan 2 desimal | Unit test presisi | Nilai yang menghasilkan pecahan (1/3 dsb) | Penyimpanan presisi internal; tampil 2 desimal | test_m1/test_m2: presisi internal PASS; CLI menampilkan 2 desimal | PASS |
| TC-RANK-01 | Ranking hanya VALID, urut S desc,M1 desc,ID asc | Dataset + tie case | Hitung skor lalu ranking | Urutan sesuai tie-break; hanya VALID | Ranking 30 record: #1 K03-002 S=67.60, #2 K03-019, ..., #30 K03-009 S=20.86. Tie case: S sama => M1 desc (T-02,T-01); M1 sama => ID asc (A-ID,B-ID) | PASS |
| TC-RANK-02 | Record non-VALID tidak masuk ranking | Fixture non-VALID | Load lenient non_valid_records + hitung | final=0; alasan tampil | `NONVALID ... final=0 failed=0`; alasan: kontaminasi di luar rentang / kontaminasi kosong. Ranking menampilkan "Record tidak masuk ranking" (CLI/E2E) | PASS |
| TC-SEARCH-01 | Linear Search ID | Data ada/tidak ada | Cari ID existing/missing | Mengembalikan match pertama / null | Unit tests PASS; E2E PASS | PASS |
| TC-SEARCH-02 | Linear Search jenis sampah | Data ada/tidak ada | Cari ORGANIK / XYZ | Mengembalikan match pertama / tidak ditemukan | Unit tests PASS (ORGANIK->A, B3 tidak ditemukan); E2E PASS | PASS |
| TC-STACK-01 | Stack LIFO push/pop/peek/overflow/underflow | Unit test + E2E | Push/pop/peek; overflow 101; underflow kosong | LIFO benar; overflow/underflow ditolak aman | test_stack_csv 83 PASS; E2E riwayat tampil (terbaru di atas) dan operasi tidak crash | PASS |
| TC-UNDO-01 | Undo tambah/ubah/hapus/muat/simpan | E2E | Tambah/ubah/hapus lalu undo; simpan lalu undo | State dipulihkan sesuai aksi | Unit/E2E tahap 09 sebelumnya PASS; tahap 10 E2E meliputi simpan/muat dan riwayat (log `stage10_e2e_cli.log`) | PASS |
| TC-FILE-01 | Save/load round-trip & atomic | Unit test | Save lalu load; save gagal saat invalid | Data sama; file lama utuh saat gagal | test_stack_csv PASS (round-trip, escaping, atomic save, temp file dibersihkan) | PASS |
| TC-FILE-02 | Load file tidak ada/list kosong aman | App | Menu 10 path tidak ada; menu 1/5/6/7/8/9/11/12 saat kosong | Error jelas, tidak crash | E2E empty: "Gagal memuat CSV: tidak dapat membuka file..." ; menu kosong aman | PASS |
| TC-ROBUST-01 | EOF saat input | App | EOF saat tambah (input "2" lalu EOF) | Keluar bersih tanpa loop/crash | `stage10_eof_cli.log` exit 0 | PASS |
| TC-CALLSTACK-01 | Call stack runtime nyata | E2E ranking | Menu 6 | Trace `[CALL]/[RETURN]` tampil untuk buildRanking/selectionSort | `stage10_e2e_cli.log` menampilkan trace showRanking->buildRanking->selectionSortByPriority | PASS |
| TC-PTR-01 | Peta pointer/list traversal | E2E | Menu 13 | Menampilkan alamat head/node/next | E2E menampilkan peta pointer (alamat hex) | PASS |
| TC-WEB-01 | Demo web parity dengan C++17 | Folder `web/` | - | Nilai M1/M2/S/ranking/pencarian/status sama | Tahap 12: `web/` dibuat; 11 vector parity PASS (diff kosong); UI browser **NOT RUN** (tidak ada browser headless) | PASS (logika) / NOT RUN (UI) |

## Kasus batas/khusus yang dicakup

- **Normal**: load 30 record, tambah/ubah/cari/hapus, hitung skor, ranking, simpan/muat.
- **Kosong**: list kosong (menu 1/5/6/7/8/9/11/12) aman.
- **Duplikat**: ID duplikat ditolak (append/loader).
- **Tidak ditemukan**: ID/kategori tidak ada -> pesan jelas/null sesuai API.
- **Nilai batas**: kontaminasi 0 dan 100; bahaya 0 dan 4; potensi 0 dan 100; volume 1 dan 500 (dalam test/unit + dataset).
- **Invalid**: kategori tak dikenal, bahaya 5, potensi -1/101, volume 0/-5, kontaminasi -1/101, parse error CSV.
- **Incomplete**: field kosong untuk jenis/karakteristik/kontaminasi/bahaya/potensi/volume.
- **Tie**: S sama dibandingkan M1 desc; S/M1 sama dibandingkan ID asc.

## Pemeriksaan formula (bukti numerik)

Contoh dari `docs/logs/stage10_dataset_checks.log` (setelah `calculateAllScores` pada dataset 30):

| ID | M1 | M2 | S = 0.50*M1 + 0.50*M2 |
|---|---:|---:|---:|
| K03-001 | 82.90 | 33.95 | 58.43 |
| K03-002 | 100.00 | 35.20 | 67.60 |
| K03-003 | 18.50 | 45.00 | 31.75 |
| K03-004 | 9.00 | 40.00 | 24.50 |
| K03-009 | 28.36 | 13.37 | 20.86 |
| K03-014 | 95.79 | 35.01 | 65.40 |

Ranking akhir dataset: 30/30 VALID ter-ranking. Peringkat 1 = K03-002 (S=67.60, M1=100.00), peringkat 30 = K03-009 (S=20.86, M1=28.36). Tidak ada record eksklusi.

## Cakupan materi algoritma (bukti)

- **Sorting manual (Selection Sort)**: `src/algorithms.cpp` (`selectionSortByPriority`); diuji urutan terbalik/tie/non-VALID (25 pemeriksaan PASS).
- **Searching manual (Linear Search)**: `linearSearchById`/`linearSearchByJenis`; diuji found/not-found (PASS).
- **Pointer**: `Node*`, `head/tail/next`, update/delete by pointer; peta pointer CLI.
- **Linked List manual**: singly linked list CRUD/count/clear/move/swap; tanpa `std::list`.
- **Stack LIFO manual**: `ActivityStack` array tetap 100; push/pop/peek/overflow/underflow/undo (83 PASS).
- **Call Stack**: trace runtime `showRanking -> buildRanking -> selectionSortByPriority` terlihat di menu 6.

Pemeriksaan larangan STL pengganti: `grep` untuk `std::sort/find/list/stack` di `src/` dan `tests/` tidak menemukan penggunaan (PASS).

## Defect / masalah tersisa

- **Tidak ada defect baru yang diperbaiki pada tahap 10** (tahap ini fokus pengujian/pelaporan).
- **Keterbatasan diketahui (bukan diubah, sesuai tahap sebelumnya):** save selalu menulis metadata `seed=42`; load manual menerima jumlah record berapa pun selama VALID (aturan 30 diberlakukan pada load dataset awal app); `statusReason` lama pada record yang berhasil diskor tidak dibersihkan otomatis (tidak berdampak pada dataset all-VALID); riwayat tidak dipersistenkan.
- **Web parity:** NOT RUN karena `web/` belum dibuat.
- **Render Mermaid:** NOT RUN (`mmdc` tidak tersedia; dari tahap sebelumnya).

## Cara re-run

```bash
make clean && make build
make clean && make test
make clean && make test-asan
python3 /tmp/opencode/run_e2e.py   # atau jalankan skrip E2E yang sama
make clean
```
