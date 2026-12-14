# PROGRESS.md — K03 Pengelolaan dan Pemilahan Sampah

> Diperbarui berdasarkan bukti aktual. Status: `DONE`, `IN_PROGRESS`, `PENDING`, `FAILED`,
> `NOT RUN`, atau `BLOCKED`. Jangan menandai `DONE` tanpa hasil yang benar-benar diperiksa.

## Ringkasan status 12 tahap

| Tahap | Judul | Status | Catatan singkat |
|---:|---|---|---|
| 01 | Analisis kebutuhan dan spesifikasi | DONE | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` dibuat; tanpa coding fitur. |
| 02 | Desain IPO dan flowchart | DONE | `docs/design.md` dibuat; tanpa source aplikasi. |
| 03 | Generator 30 data sintetis C++17 | DONE | 30 record valid, seed 42, reproducible; build PASS. |
| 04 | Pointer, linked list manual, CRUD | DONE | Source modular, 84 pemeriksaan PASS, ASan/UBSan PASS; load 30 record transactional. |
| 05 | Sorting, searching, call stack | DONE | Selection Sort + Linear Search manual, tie-break, call trace; 109 pemeriksaan PASS, ASan/UBSan PASS. |
| 06 | Implementasi M1 | DONE | Mapping 50/30/20, COST min–maks, penolakan kategori tak dikenal; 161 pemeriksaan PASS, ASan/UBSan PASS. |
| 07 | Implementasi M2 | DONE | Ordinal bahaya, BENEFIT potensi, URGENCY volume, `max == min`; 216 pemeriksaan PASS, ASan/UBSan PASS. |
| 08 | Integrasi menu dan ranking | DONE | `S = 0.50*M1 + 0.50*M2`; ranking final hanya VALID; 257 pemeriksaan PASS, ASan/UBSan PASS. |
| 09 | Stack LIFO dan file handling | PENDING | — |
| 10 | Pengujian fungsional dan algoritma | PENDING | — |
| 11 | Validasi data, statistik, sensitivitas | PENDING | — |
| 12 | Dokumentasi, demo, audit final | PENDING | — |

## Bahan sumber

| Berkas | Kegunaan |
|---|---|
| `00_README.md` | Aturan umum, batas AI/biaya, publikasi, hasil akhir. |
| `01_analisis_spesifikasi.md` | Spesifikasi K03, indikator, bobot, formula, tugas tahap 01. |
| `02_desain_ipo_flowchart.md` | Tugas desain IPO, pseudocode, flowchart, dan kompleksitas tahap 02. |
| `03_generator_30_data_cpp17.md` | Tugas generator 30 data sintetis C++17 tahap 03. |
| `04_pointer_linked_list_crud.md` | Tugas pointer, linked list manual, CRUD, dan load CSV tahap 04. |
| `05_sort_search_callstack.md` | Tugas Selection Sort, Linear Search, tie-break, dan Call Stack tahap 05. |
| `06_implementasi_m1.md` | Tugas implementasi M1: jenis, kontaminasi COST, karakteristik. |
| `07_implementasi_m2.md` | Tugas implementasi M2: bahaya URGENCY, potensi BENEFIT, volume URGENCY. |
| `PROJECT_SPEC.md` | Spesifikasi proyek hasil tahap 01. |
| `AGENTS.md` | Aturan kerja OpenCode. |
| `docs/design.md` | Desain IPO, struktur data, pseudocode, flowchart Mermaid, dan kompleksitas. |
| `tools/generate_data.cpp` | Generator dataset sintetis C++17. |
| `data/dataset_synthetic.csv` | Dataset sintetis 30 record, seed 42. |
| `docs/data_dictionary.md` | Definisi kolom, distribusi, hubungan, asumsi, dan keterbatasan. |
| `src/model.*`, `src/validation.*` | Model `Candidate` dan klasifikasi status record. |
| `src/linked_list.*` | `Node` dan singly linked list manual dengan CRUD. |
| `src/csv_loader.*` | Loader CSV transactional dengan nomor baris error. |
| `src/algorithms.*` | Selection Sort manual, Linear Search ID/jenis, dan komparator prioritas. |
| `src/ranking.*` | Alur `showRanking -> buildRanking` dan trace Call Stack runtime. |
| `src/m1.*` | Konversi indikator M1, normalisasi COST, dan perhitungan batch record `VALID`. |
| `src/m2.*` | Ordinal bahaya, normalisasi BENEFIT potensi/volume, dan perhitungan batch M2. |
| `src/scoring.*` | Integrasi M1+M2, formula `S = 0.50*M1 + 0.50*M2`, dan eligibility ranking. |
| `src/main.cpp`, `Makefile` | Aplikasi console tahap 04–08 dan target build/test. |
| `tests/test_linked_list.cpp`, `tests/test_algorithms.cpp`, `tests/test_m1.cpp`, `tests/test_m2.cpp`, `tests/test_scoring.cpp`, `tests/fixtures/` | Test linked list, loader, sorting, searching, call stack, M1, M2, dan skor akhir. |
| `docs/algorithm_notes.md` | Pseudocode, trace, kompleksitas, dan lokasi kode tahap 05. |
| `docs/m1_method.md` | Formula M1, mapping, normalisasi COST, penanganan status, contoh, dan bukti tahap 06. |
| `docs/m2_method.md` | Formula M2, ordinal bahaya, normalisasi BENEFIT, penanganan status, contoh, dan bukti tahap 07. |
| `docs/final_scoring.md` | Integrasi M1+M2, formula `S`, eligibility, ranking final, menu, dan bukti tahap 08. |
| `docs/logs/stage04_*.log`–`docs/logs/stage08_*.log` | Bukti build/test/sanitizer, demo, trace, M1, M2, skor akhir, dan E2E tahap 04–08. |

Catatan: tidak ditemukan workbook data dictionary atau dokumen pembagian kelompok terpisah di
workspace. Data dictionary K03 diambil dari tabel indikator pada `01_analisis_spesifikasi.md`.

## Tahap 01 — Analisis kebutuhan dan spesifikasi

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat
- `PROJECT_SPEC.md` — masalah, tujuan, aktor, ruang lingkup, fitur inti, non-fitur, kebutuhan
  fungsional/nonfungsional, IPO, data dictionary indikator, aturan konversi, agregasi, status data,
  pemetaan enam materi RPS, asumsi, risiko, batasan, acceptance criteria.
- `AGENTS.md` — aturan kerja OpenCode untuk seluruh tahap.
- `PROGRESS.md` — status 12 tahap dan bukti tahap 01.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `ls -la` dan `git status` | Working tree bersih sebelum perubahan; repository `main`, remote `origin` tersedia. |
| `ls -l PROJECT_SPEC.md AGENTS.md` | Kedua file ada: `PROJECT_SPEC.md` 20.171 byte, `AGENTS.md` 4.286 byte. |
| `wc -l PROJECT_SPEC.md AGENTS.md` | `PROJECT_SPEC.md` 314 baris; `AGENTS.md` 69 baris; total 383 baris. |
| `grep` total bobot | M1 = 50% + 30% + 20% = 100%; M2 = 40% + 35% + 25% = 100%. |
| `grep` enam materi | Keenam materi RPS dan pemetaan fungsinya tercantum di `PROJECT_SPEC.md`. |

### Bukti tidak melakukan coding fitur
- Tidak ada file source C++ (`.cpp`/`.hpp`) yang dibuat pada tahap ini.
- Tidak ada dataset yang dibuat pada tahap ini.
- Tidak ada perintah build/test aplikasi yang diklaim; build/test aplikasi berstatus `NOT RUN`
  karena memang belum ada source aplikasi pada tahap ini.

### Hasil pemeriksaan isi
- Bobot tidak diubah dari spesifikasi: M1 50/30/20, M2 40/35/25.
- Formula akhir tercatat: `S = 0.50*M1 + 0.50*M2`.
- Aturan BENEFIT, COST, URGENCY, ordinal, kategori, dan `max == min` (skor 50) tercatat.
- Status `VALID`, `DATA_INCOMPLETE`, `INVALID` terdefinisi; hanya `VALID` dihitung dan diranking.
- Enam materi RPS dipetakan ke fungsi aplikasi nyata dan bukti yang harus ada.
- Asumsi penting dicatat: pemetaan ordinal langsung tingkat bahaya, cakupan min–maks, penamaan field.

### Masalah tersisa
- Workbook data dictionary eksternal tidak tersedia di workspace; definisi memakai tabel indikator
  pada prompt 01. Jika dosen menyediakan workbook resmi, cocokkan ulang sebelum tahap implementasi.
- Asumsi pada `PROJECT_SPEC.md` bagian 15 perlu dikonfirmasi sebelum simulasi final.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.

## Tahap 02 — Desain IPO, pseudocode, flowchart, dan kompleksitas

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat
- `docs/design.md` — IPO keseluruhan dan IPO M1/M2, struktur `Candidate`/`Node`/linked list/stack,
  menu aplikasi, alur Call Stack, pseudocode, enam flowchart Mermaid, aturan validasi/status/ranking,
  error handling, dan analisis kompleksitas.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `wc -l docs/design.md` | 824 baris. |
| `grep -c '^```mermaid$' docs/design.md` | 6 blok Mermaid. |
| `grep -c '^flowchart TD$' docs/design.md` | 6 flowchart diawali `flowchart TD`. |
| `find . -name '*.cpp' -o -name '*.hpp' -o -name '*.h'` | Tidak ada file source aplikasi yang dibuat. |
| Pemeriksaan struktur Mermaid (Node, `/tmp/check_mermaid.js`) | 6/6 blok lolos pemeriksaan dasar: header, edge, keseimbangan kutip/kurung. |
| `npx --no-install mmdc --version` | `mmdc` tidak tersedia; render Mermaid berstatus `NOT RUN`. |

### Cakupan desain yang diperiksa
- IPO keseluruhan serta IPO modul M1 dan M2 tersedia, termasuk rumus bobot.
- Struktur `Candidate`, `Node`, singly linked list, `ActivityStack`, dan ruang kerja ranking ditetapkan.
- Menu 0–10 beserta handler dan pemetaan enam materi tersedia.
- Alur Call Stack runtime nyata didokumentasikan; bukan struktur `CallStack` palsu.
- Pseudocode validasi, klasifikasi status, M1, M2, normalisasi, Selection Sort, Linear Search,
  Stack LIFO, save, dan load transactional tersedia.
- Flowchart Mermaid tersedia untuk alur utama, input/validasi, hitung skor, sorting/ranking,
  searching, serta penyimpanan/pemuatan.
- Kompleksitas dicatat: Selection Sort O(n²), Linear Search O(n), traversal linked list O(n),
  push/pop/peek stack O(1), dan total ranking O(n²).
- Aturan ranking: hanya `VALID`, `S` menurun, `M1` menurun, `ID` menaik; tanpa pembulatan.
- Field numerik opsional agar data kosong menjadi `DATA_INCOMPLETE`, bukan 0.
- Record non-`VALID` dapat berada di list untuk ditampilkan alasannya, tetapi tidak dihitung/diranking.
- Save hanya diizinkan bila seluruh record `VALID`; load ketat dan transactional untuk file all-`VALID`.
- Tidak ada source code aplikasi yang ditulis pada tahap ini.

### Masalah tersisa
- Rendering Mermaid belum dijalankan karena `mmdc` tidak terpasang. Struktur dasar sudah diperiksa,
  tetapi validasi render penuh perlu dilakukan pada tahap dokumentasi/demo jika alat tersedia.
- Keputusan desain "record non-`VALID` boleh berada di list; save hanya jika semua `VALID`; load ketat
  all-`VALID`" perlu diterapkan konsisten pada tahap 04 dan 09.
- Asumsi `PROJECT_SPEC.md` bagian 15 (ordinal bahaya dan cakupan min–maks) masih berlaku.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.

## Tahap 03 — Generator 30 data sintetis C++17

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat
- `tools/generate_data.cpp` — generator C++17 dengan `std::mt19937`, distribusi kondisional per
  kategori, validasi mandiri, dan keluaran CSV.
- `data/dataset_synthetic.csv` — tepat 30 record sintetis, seed 42, `data_origin=SYNTHETIC`.
- `docs/data_dictionary.md` — skema, satuan, rentang, distribusi, hubungan, edge case, asumsi,
  dan keterbatasan.
- `docs/logs/stage03_generator.log` — log build, run, validasi, dan reproduksibilitas.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data` | Exit 0, tanpa peringatan. Build `PASS`. |
| `./generate_data` | `records=30 seed=42 data_origin=SYNTHETIC`. Run `PASS`. |
| `wc -l data/dataset_synthetic.csv` | 31 baris = 1 header + 30 data. |
| Pemeriksaan awk field/ID/kategori/rentang/metadata | `rows=30 unique_ids=30`, semua `bad_*=0`, `duplicate=0`. `PASS`. |
| Pemeriksaan kategori | ORGANIK=9, ANORGANIK_DAUR_ULANG=8, RESIDU=8, B3=5. |
| Pemeriksaan rentang | kontaminasi 0,00–100,00; bahaya 0–4; potensi 0,00–100,00; volume 1,00–500,00. |
| Dua kali generate + `sha256sum` | Hash identik `68b40427...a95503d`; reproducible `PASS`. |
| `rm -f generate_data` | Binary build dihapus agar tidak masuk repository; source tetap tersedia. |

### Cakupan yang diperiksa
- Tepat 30 record, ID unik `K03-001`–`K03-030`.
- Seluruh record dataset utama `VALID`; tidak ada field kosong atau nilai di luar rentang.
- Kategori jenis dan karakteristik memakai whitelist; semua kategori jenis muncul.
- Nilai bergantung pada kategori: organik, anorganik daur ulang, residu, dan B3 memiliki profil
  kontaminasi, bahaya, potensi daur ulang, karakteristik, dan volume yang berbeda.
- Empat edge case sah disiapkan: `K03-001` (anorganik batas rendah), `K03-002` (kontaminasi 0,
  potensi 100), `K03-003` (kontaminasi 100, volume 500), `K03-004` (bahaya 4, volume 1).
- CSV memuat header lengkap dan kolom metadata `data_origin=SYNTHETIC`, `seed=42`.
- Nilai numerik ditulis 2 desimal; tidak ada pembulatan skor indikator pada tahap ini.

### Masalah tersisa
- Dataset utama sengaja hanya berisi record `VALID`; fixture `DATA_INCOMPLETE`/`INVALID` belum dibuat
  dan akan dipisahkan saat pengujian tahap 10.
- Reproduksibilitas terverifikasi pada lingkungan `g++` ini; implementasi distribusi standard library
  dapat berbeda antar-kompiler, tetapi seed + algoritma yang sama pada lingkungan ini menghasilkan
  file identik.
- Binary generator tidak disimpan; build ulang dengan perintah pada log saat diperlukan.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.

## Tahap 04 — Pointer, linked list manual, dan CRUD

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat
- `src/model.hpp`, `src/model.cpp` — `Candidate`, `RecordStatus`, dan whitelist kategori.
- `src/validation.hpp`, `src/validation.cpp` — `RawRecord`, klasifikasi `VALID`/`DATA_INCOMPLETE`/
  `INVALID`, parsing numerik ketat, deteksi field kosong/tidak diketahui, dan alasan status.
- `src/linked_list.hpp`, `src/linked_list.cpp` — `Node` dengan `next`, `CandidateList` singly
  linked list manual, `head`/`tail`/`count`, append, update, delete, clear, move, swap, traversal.
- `src/csv_loader.hpp`, `src/csv_loader.cpp` — loader CSV transactional, header 9 kolom, metadata
  `SYNTHETIC`, seed, duplikat ID, nomor baris error, dan opsi strict/lenient.
- `src/main.cpp` — aplikasi console tahap 04: muat dataset, tampil, tambah, ubah, hapus, cari ID,
  jumlah record, keluar.
- `tests/test_linked_list.cpp` — harness test tanpa framework eksternal.
- `tests/fixtures/parse_error.csv`, `tests/fixtures/duplicate_id.csv`,
  `tests/fixtures/non_valid_records.csv` — fixture error kecil, bukan dataset uji tahap 10.
- `Makefile` — target `build`, `test`, `test-asan`, `clean`.
- `docs/logs/stage04_tests.log`, `docs/logs/stage04_app_demo.log` — bukti perintah dan hasil.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `make clean && make test` | Build test exit 0; **84 pemeriksaan, 0 gagal**. |
| `make build` | Build `app` exit 0, tanpa warning. **PASS**. |
| `make test-asan` | Build/run dengan `-fsanitize=address,undefined`; **84 pemeriksaan, 0 gagal**; tidak ada laporan ASan/UBSan. **PASS**. |
| Demo `./app` dengan input tambah/peta pointer/cari/ubah/cari/hapus/jumlah/keluar | Dataset dimuat 30 record; tambah `TEST-1` VALID; peta pointer menampilkan 31 node dan alamat `head`/`next`; cari/ubah berhasil; hapus `TEST-1`; jumlah kembali 30. **PASS**. |
| Pencarian `std::list`, `std::stack`, `std::sort`, `std::find` di `src/` dan `tests/` | Tidak ada kecocokan. Algoritma pencarian/penghapusan memakai traversal pointer manual. |
| `git status --short` | Semua file baru masih untracked; tidak ada commit/push. |

### Cakupan yang diperiksa
- List kosong: `empty`, `count`, `head`, pencarian, update, dan delete berperilaku aman.
- Satu record dan banyak record: append, traversal urutan, `head`, `next`, pencarian ID.
- Menu debug menampilkan alamat `head`, alamat setiap `Node*`, dan alamat `next` saat traversal.
- Duplikat ID ditolak pada append dan update; update ke ID yang sudah ada tidak mengubah data.
- ID kosong ditolak; ID tidak ditemukan ditolak dengan pesan yang sesuai.
- Hapus head, tengah, dan tail berhasil; count/head/tail konsisten; hapus ID yang sudah tidak ada gagal.
- `clear`, move constructor, move assignment, swap, dan destruktor tidak meninggalkan dangling pointer,
  double free, atau leak berdasarkan ASan/UBSan.
- Validasi: data kosong menjadi `DATA_INCOMPLETE` dan tetap `nullopt`, bukan 0; nilai di luar rentang
  dan kategori tak dikenal menjadi `INVALID`; nilai yang tetap dapat ditampilkan disimpan; gagal parse
  dan ID kosong tidak `storable`.
- Loader dataset: tepat 30 record, semua `VALID`, head `K03-001`, pencarian `K03-002` berhasil.
- Loader error: baris rusak dan duplikat melaporkan nomor baris; target lama tetap utuh
  (transactional); file tidak ada dan jumlah record salah ditolak.
- Mode lenient memuat record `INVALID`/`DATA_INCOMPLETE` untuk kebutuhan pengujian tanpa
  memasukkannya ke ranking; mode strict menolak file yang tidak seluruhnya `VALID`.
- Record non-`VALID` yang masih `storable` dapat berada di list untuk menampilkan alasan, tetapi belum
  dihitung/diranking pada tahap ini.

### Masalah tersisa
- Menu aplikasi masih terbatas pada CRUD tahap 04; sorting, searching formal, M1/M2, ranking, call
  stack, Stack LIFO, dan save/load terintegrasi dikerjakan pada tahap 05–09.
- Load strict hanya menerima file all-`VALID`; kebijakan save/load final harus konsisten di tahap 09.
- Fixture di `tests/fixtures/` hanya untuk menguji loader; matriks pengujian lengkap tetap tahap 10.
- Render Mermaid masih `NOT RUN` karena `mmdc` tidak tersedia; tidak berubah dari tahap 02.
- Binary `app`, `test_linked_list`, dan `test_linked_list_asan` dihapus setelah pengujian agar tidak
  masuk repository.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.

## Tahap 05 — Sorting, searching, dan Call Stack

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat
- `src/algorithms.hpp`, `src/algorithms.cpp` — Selection Sort manual pada singly linked list,
  komparator prioritas, Linear Search ID, dan Linear Search `jenis_sampah`.
- `src/ranking.hpp`, `src/ranking.cpp` — alur `showRanking -> buildRanking ->
  selectionSortByPriority` dengan trace Call Stack runtime.
- `tests/test_algorithms.cpp` — test sort, tie-break, search, ranking, dan urutan trace.
- `docs/algorithm_notes.md` — pseudocode, trace, kompleksitas, lokasi kode, dan bukti pengujian.
- `docs/logs/stage05_tests.log` — log build/test/ASan/UBSan.
- `docs/logs/stage05_ranking_trace.log` — log ranking dan trace Call Stack dari aplikasi.
- `src/main.cpp` — menu ranking debug, pencarian ID memakai Linear Search, pencarian jenis sampah,
  dan fungsi `mainMenu`.
- `Makefile` — target test algoritma dan sanitizer untuk dua binary test.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `make clean && make test` | Build dua binary test exit 0; **84 + 25 = 109 pemeriksaan, 0 gagal**. |
| `make build` | Build `app` exit 0, tanpa warning. **PASS**. |
| `make test-asan` | Dua binary test dengan `-fsanitize=address,undefined`; **109 pemeriksaan, 0 gagal**; tanpa laporan sanitizer. **PASS**. |
| Demo `./app` opsi ranking, cari jenis, cari ID | Ranking 30 record `VALID`; trace bersarang tampil; `ORGANIK` dan `K03-002` ditemukan. **PASS**. |
| Pencarian `std::list`, `std::stack`, `std::sort`, `std::find` di `src/` dan `tests/` | Tidak ada kecocokan. |
| `git status --short` | Semua file baru masih untracked; tidak ada commit/push. |

### Cakupan yang diperiksa
- Selection Sort manual menukar seluruh `Candidate`; tidak memakai algoritma STL.
- Urutan tie-break: VALID lebih dahulu, `S` menurun, `M1` menurun, `ID` menaik.
- Data kosong, satu elemen, urutan terbalik, skor seri, dan record non-`VALID` diuji.
- Linear Search ID dan `jenis_sampah` mengembalikan match pertama; target tidak ditemukan `nullptr`.
- Alur `showRanking -> buildRanking -> selectionSortByPriority` adalah pemanggilan fungsi nyata.
- Trace `[CALL]`/`[RETURN]` diperiksa bersarang dan dapat dimatikan.
- `buildRanking` menghitung hanya record `VALID`; record invalid tetap di bawah dan tidak diranking.
- Skor aplikasi masih nol karena M1/M2 baru dihitung pada tahap 06–07; pengujian algoritma memakai
  skor sintetis secara terpisah.

### Masalah tersisa
- Integrasi perhitungan M1/M2 dan ranking final baru tahap 06–08.
- Selection Sort tidak stabil, tetapi tie-break `S`, `M1`, `ID` membuat urutan deterministik.
- Record non-`VALID` belum masuk ranking; kebijakan save/load final menunggu tahap 09.
- Render Mermaid masih `NOT RUN` karena `mmdc` tidak tersedia.
- Binary build dihapus setelah pengujian agar tidak masuk repository.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.

## Tahap 06 — Implementasi M1

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat/diubah
- `src/m1.hpp`, `src/m1.cpp` — konstanta bobot `50/30/20`, mapping jenis/karakteristik, normalisasi
  COST kontaminasi, `calculateM1`, dan `calculateM1ForValidRecords`.
- `tests/test_m1.cpp` — 52 pemeriksaan mapping, batas COST, `max == min`, presisi, status, kategori
  tak dikenal, integrasi dataset, dan kalkulasi ulang.
- `src/model.hpp` — flag `m1Calculated` untuk menandai skor M1 sudah dihitung.
- `src/model.cpp` — whitelist karakteristik diselaraskan menjadi empat kategori rubrik; `SULIT_TERURAI`
  tidak lagi diterima sebagai `VALID`.
- `src/main.cpp` — menu 11 hitung M1, tampilan skor M1, dan judul aplikasi tahap 06.
- `Makefile` — `src/m1.cpp` masuk core, target `test_m1` dan `test_m1_asan`.
- `docs/m1_method.md` — formula, mapping, normalisasi, penanganan status, contoh, dan batasan.
- `docs/algorithm_notes.md` — catatan keterbatasan tahap 05 diperbarui untuk status M1 tahap 06.
- `docs/logs/stage06_tests.log`, `docs/logs/stage06_m1_demo.log` — bukti build/test/sanitizer dan demo.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `make build` | Build `app` exit 0, tanpa warning. **PASS**. |
| `make test` | Tiga binary test exit 0; **84 + 25 + 52 = 161 pemeriksaan, 0 gagal**. **PASS**. |
| `make test-asan` | Tiga binary test dengan `-fsanitize=address,undefined`; **161 pemeriksaan, 0 gagal**; tanpa laporan sanitizer. **PASS**. |
| Demo `./app` opsi 11, 9, 5 `K03-002`, 5 `K03-004` | M1 dihitung 30/30; rentang kontaminasi 0–100; ranking menampilkan M1; K03-002 M1=100,00; K03-004 M1=9,00. **PASS**. |
| Pencarian `std::list`, `std::stack`, `std::sort`, `std::find` di `src/` dan `tests/` | Tidak ada kecocokan; algoritma manual tetap dipakai. |
| `make clean` | Binary `app`, tiga binary test, dan tiga binary ASan dihapus. |

### Cakupan yang diperiksa
- Bobot M1 tetap `50/30/20` dan berjumlah 100; tidak ada perubahan formula/rubrik.
- Jenis: `ORGANIK=100`, `ANORGANIK_DAUR_ULANG=75`, `RESIDU=25`, `B3=0`.
- Karakteristik: `MUDAH_TERURAI=100`, `DAPAT_DIDAUR_ULANG=80`, `RESIDU=30`, `BERBAHAYA=0`.
- COST kontaminasi memakai `100*(max-value)/(max-min)`; nilai minimum dataset menjadi 100,
  maksimum menjadi 0, dan `max == min` menjadi 50.
- Min–maks dihitung dari record `VALID` yang dapat diskor; record gagal tidak masuk rentang.
- Skor disimpan tanpa pembulatan; tampilan memakai dua desimal.
- `M1 = 0.50*jenis + 0.30*kontaminasi + 0.20*karakteristik`.
- Field kosong menjadi `DATA_INCOMPLETE`; kategori tak dikenal menjadi `INVALID`; tidak ada skor default.
- Dataset 30 record: 30/30 terhitung, tanpa kegagalan; K03-001=82,90; K03-002=100,00;
  K03-003=18,50; K03-004=9,00.
- `SULIT_TERURAI` tidak termasuk rubrik; record tersebut ditolak, bukan diberi angka default.
- M2 dan `S` belum dihitung; ranking setelah menu 11 terurut melalui tie-break M1.

### Masalah tersisa
- Integrasi M1 + M2 + `S` dan ranking final baru tahap 07–08.
- `statusReason` untuk record yang berhasil diskor tidak dibersihkan otomatis; belum berdampak pada
  dataset all-`VALID` dan akan ditangani saat integrasi validasi final.
- Render Mermaid masih `NOT RUN` karena `mmdc` tidak tersedia.
- Binary build dihapus setelah pengujian agar tidak masuk repository.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.

## Tahap 07 — Implementasi M2

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat/diubah
- `src/m2.hpp`, `src/m2.cpp` — bobot `40/35/25`, ordinal bahaya, normalisasi BENEFIT potensi/volume,
  `calculateM2`, dan `calculateM2ForValidRecords`.
- `tests/test_m2.cpp` — 55 pemeriksaan bobot, ordinal, `max == min`, batas, NaN/inf, field kosong,
  status, integrasi dataset, independensi M1, dan kalkulasi ulang.
- `src/model.hpp` — flag `m2Calculated` untuk menandai skor M2 sudah dihitung.
- `src/main.cpp` — menu 12 hitung M2, tampilan skor M2, dan judul aplikasi tahap 07.
- `Makefile` — `src/m2.cpp` masuk core, target `test_m2` dan `test_m2_asan`.
- `docs/m2_method.md` — formula, mapping ordinal, normalisasi, validasi, contoh, dan batasan.
- `docs/logs/stage07_tests.log`, `docs/logs/stage07_m2_demo.log` — bukti build/test/sanitizer dan demo.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `make build` | Build `app` exit 0, tanpa warning. **PASS**. |
| `make test` | Empat binary test exit 0; **84 + 25 + 52 + 55 = 216 pemeriksaan, 0 gagal**. **PASS**. |
| `make test-asan` | Empat binary test dengan `-fsanitize=address,undefined`; **216 pemeriksaan, 0 gagal**; tanpa laporan sanitizer. **PASS**. |
| Demo `./app` opsi 11, 12, 9, 5 `K03-001`, 5 `K03-003` | M1 30/30; M2 30/30; rentang potensi 0–100, volume 1–500; K03-001 M2=33,95; K03-003 M2=45,00. **PASS**. |
| Pencarian `std::list`, `std::stack`, `std::sort`, `std::find` di `src/` dan `tests/` | Tidak ada kecocokan; algoritma manual tetap dipakai. |
| `make clean` | Binary `app`, empat binary test, dan empat binary ASan dihapus. |

### Cakupan yang diperiksa
- Bobot M2 tetap `40/35/25` dan berjumlah 100; formula/rubrik tidak diubah.
- Bahaya level 0–4 dipetakan langsung ke `0/25/50/75/100`; level di luar rentang ditolak.
- Potensi daur ulang memakai BENEFIT min–maks; volume memakai URGENCY/BENEFIT min–maks.
- `max == min` memberi skor 50 untuk potensi/volume; ordinal bahaya tetap memakai rubrik langsung.
- Nilai potensi `0..100`; volume `1..500` kg/hari; NaN/inf dan nilai di luar rentang menjadi `INVALID`.
- Field kosong menjadi `DATA_INCOMPLETE`; tidak ada skor default.
- Dataset 30 record: 30/30 terhitung, tanpa kegagalan; rentang potensi 0–100 dan volume 1–500.
- Contoh: K03-001=33,95; K03-002=35,20; K03-003=45,00; K03-004=40,00.
- M2 tidak menghapus hasil M1; M1 dan M2 masih independen.
- `S` belum dihitung; ranking setelah menu 11/12 masih memakai tie-break M1.

### Masalah tersisa
- Integrasi M1 + M2 + `S` dan ranking final baru tahap 08.
- `statusReason` untuk record yang berhasil diskor tidak dibersihkan otomatis; belum berdampak pada
  dataset all-`VALID` dan akan ditangani saat integrasi validasi final.
- Render Mermaid masih `NOT RUN` karena `mmdc` tidak tersedia.
- Binary build dihapus setelah pengujian agar tidak masuk repository.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.

## Tahap 08 — Integrasi menu dan ranking

**Tanggal:** 2026-12-14
**Status:** DONE

### File dibuat/diubah
- `src/scoring.hpp`, `src/scoring.cpp` — bobot akhir 50/50, formula `S`, eligibility, dan
  `calculateAllScores()` yang menjalankan M1 lalu M2 sebelum memberi skor akhir.
- `src/ranking.cpp` — ranking final hanya `VALID` ber-`scored`, tampilan `S/M1/M2`, dan bagian
  “Record tidak masuk ranking” berisi status serta alasan.
- `src/main.cpp` — menu terintegrasi tahap 08, hitung semua skor, ranking final, tampilan `S` pada
  detail record, serta stub riwayat/simpan untuk tahap 09.
- `src/model.hpp` — tidak berubah; field `skorAkhir` dan `scored` dari tahap sebelumnya dipakai.
- `Makefile` — `src/scoring.cpp` masuk core, target `test_scoring` dan `test_scoring_asan`.
- `tests/test_scoring.cpp` — 41 pemeriksaan formula, eligibility, list kosong, `max == min`, dataset,
  eksklusi non-`VALID`, alasan eksklusi, dan kalkulasi ulang.
- `docs/final_scoring.md` — formula, urutan integrasi, aturan ranking, menu, Call Stack, contoh, dan
  bukti tahap 08.
- `docs/logs/stage08_tests.log`, `docs/logs/stage08_e2e.log`,
  `docs/logs/stage08_eof_empty.log` — bukti build/test/sanitizer, E2E 30 record, serta EOF/list kosong.
- `PROGRESS.md` — status tahap 08 dan ringkasan bukti.

### Perintah yang dijalankan dan hasil aktual
| Perintah | Hasil |
|---|---|
| `make build` | Build `app` exit 0, tanpa warning. **PASS**. |
| `make test` | Lima binary test exit 0; **84 + 25 + 52 + 55 + 41 = 257 pemeriksaan, 0 gagal**. **PASS**. |
| `make test-asan` | Lima binary test dengan `-fsanitize=address,undefined`; **257 pemeriksaan, 0 gagal**; tanpa laporan sanitizer. **PASS**. |
| E2E `./app` dengan dataset 30 record | Input kosong/`abc`/`99` ditolak; tambah, ubah, cari ID/jenis, dan hapus `K03-031` berhasil; menu 5 menghitung 30/30 `S`; menu 6 menampilkan ranking 30 record; muat ulang, jumlah, peta pointer, stub riwayat/simpan, dan keluar berjalan. **PASS**. |
| E2E dari `/tmp` tanpa dataset | Load gagal dengan pesan jelas; menu 1/5/6/7/8/12/13/9/11 aman pada list kosong; EOF saat form tambah berhenti tanpa crash/infinite loop. **PASS**. |
| Pencarian `std::sort`, `std::find`, `std::list`, `std::stack` di `src/` dan `tests/` | Tidak ada kecocokan; algoritma manual tetap dipakai. |
| `make clean` | Binary `app`, lima binary test, dan lima binary ASan dihapus. |

### Cakupan yang diperiksa
- `S = 0.50*M1 + 0.50*M2`; bobot 50/50 berjumlah 100 dan tidak ada pembulatan sebelum agregasi.
- Hanya record `VALID` dengan M1 dan M2 lengkap yang mendapat `S` dan masuk ranking.
- Record `DATA_INCOMPLETE`/`INVALID` tidak mendapat skor default; ranking menampilkan status dan
  alasan eksklusinya.
- Ranking final: `S` menurun, `M1` menurun, `ID` menaik; Selection Sort manual tetap dipakai.
- Dataset 30 record: 30/30 mendapat `S`; K03-001=58,43; K03-002=67,60; K03-003=31,75;
  K03-004=24,50. Peringkat 1 K03-002 (`S=67,60`), peringkat 30 K03-009 (`S=20,86`).
- Detail record menampilkan skor indikator M1/M2, `M1`, `M2`, dan `S`; record belum diskor
  menampilkan `NA`.
- Menu tahap 08 mencakup tampil, tambah, ubah, hapus, hitung skor, ranking, cari ID/jenis, riwayat,
  muat, simpan, jumlah, peta pointer, dan keluar.
- Input nonangka, string kosong, pilihan di luar menu, EOF, dan list kosong tidak menyebabkan crash
  atau infinite loop.
- Riwayat aktivitas dan simpan dataset masih berupa stub beralasan karena Stack LIFO/file handling
  masuk tahap 09.

### Masalah tersisa
- Implementasi penuh riwayat aktivitas (Stack LIFO) dan simpan dataset menunggu tahap 09.
- `statusReason` lama pada record yang berhasil diskor tidak dibersihkan otomatis; dataset all-`VALID`
  saat ini tidak terdampak.
- Normalisasi hanya berlaku dalam satu dataset/skenario, bukan lintas kelompok.
- Render Mermaid masih `NOT RUN` karena `mmdc` tidak tersedia.
- Binary build dihapus setelah pengujian agar tidak masuk repository.

### Status publikasi/Git
- Tidak ada `git add`, `commit`, atau `push` pada tahap ini.
- Tidak ada perubahan visibility atau aktivasi GitHub Pages.
- Publikasi belum diminta; tidak ada URL demo yang diklaim.
