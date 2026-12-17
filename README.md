# K03 — Pengelolaan dan Pemilahan Sampah

Aplikasi simulasi UAS berbasis **C++17 console** untuk mengelola 30 data sintetis sampah, menghitung skor M1/M2/S, melakukan ranking/prioritas, serta mendemonstrasikan 6 materi struktur data/algoritma. Demo web statis disediakan sebagai antarmuka uji (bukan pengganti C++17).

> Data seluruhnya **sintetis/fiktif** (seed 42). Bukan kebijakan resmi, bukan standar keselamatan, bukan bukti empiris. Label B3/berbahaya hanya simulasi administratif — **tidak ada instruksi penanganan limbah berbahaya**.

## Tujuan
- Mengelola record sampah sintetis (CRUD) secara konsisten.
- Menghitung skor modul M1 (Pengelolaan) dan M2 (Prioritas) sesuai rubrik.
- Menghasilkan ranking hanya dari record `VALID`.
- Menunjukkan implementasi manual: Selection Sort, Linear Search, Pointer, Singly Linked List, Stack LIFO, dan Call Stack.

## Fitur utama
- Load dataset CSV (`data/dataset_synthetic.csv`, 30 record).
- Tambah/ubah/hapus/cari record (ID dan jenis sampah).
- Validasi status: `VALID`, `DATA_INCOMPLETE`, `INVALID`.
- Hitung M1, M2, dan `S = 0.50*M1 + 0.50*M2`.
- Ranking final (Selection Sort manual, tie-break: S desc, M1 desc, ID asc).
- Linear Search manual (ID / jenis sampah).
- Riwayat aksi dengan Stack LIFO manual + undo.
- Save/load CSV (format sesuai proyek).
- Demo web statis untuk uji cepat via browser.

## Kebutuhan
- C++17 compiler: `g++` (disarankan `g++ >= 9`).
- `make`.
- OS: Linux (GitHub Codespaces / Ubuntu). Tidak butuh dependency eksternal berbayar.

## Build & Run (GitHub Codespaces / Linux)

```bash
# build
make clean && make build

# jalankan aplikasi console
./app
```

Menu utama (console) mencakup: tampil data, tambah, ubah, hapus, hitung M1, hitung M2, hitung semua skor, ranking + trace call stack, cari ID, cari jenis, riwayat stack, undo, save, load, keluar.

### Menjalankan test

```bash
make clean && make test
```

Test tambahan/opsional yang tersedia di repo (lihat folder `tests/`): build manual dengan `g++ -std=c++17 -Wall -Wextra -pedantic -Isrc ...`.

### Menjalankan validator dataset (tahap 11)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tools/validate_dataset.cpp \
  src/model.cpp src/validation.cpp src/linked_list.cpp src/csv_loader.cpp \
  src/activity_stack.cpp src/algorithms.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/scoring.cpp \
  -o /tmp/opencode/validate_dataset
/tmp/opencode/validate_dataset
```

## Struktur folder

```text
.
├── README.md
├── 00_README.md ... 12_dokumentasi_demo_audit.md   # prompt/tahap
├── PROJECT_SPEC.md
├── AGENTS.md
├── PROGRESS.md
├── Makefile
├── data/
│   └── dataset_synthetic.csv            # 30 record sintetis, seed 42
├── src/                                 # source C++17 (implementasi utama)
│   ├── main.cpp
│   ├── model.*                          # struct Candidate/Node, enum status
│   ├── validation.*                     # validasi & klasifikasi status
│   ├── linked_list.*                    # singly linked list manual
│   ├── algorithms.*                     # Selection Sort + Linear Search manual
│   ├── m1.* / m2.* / scoring.*          # rumus M1/M2/S
│   ├── ranking.*                        # ranking + call stack trace
│   ├── activity_stack.*                 # stack LIFO manual (undo/riwayat)
│   └── csv_loader.*                     # load/save CSV
├── tests/                               # test C++17
├── tools/                               # generator & validator dataset
├── docs/                                # desain, metode, test plan, laporan, log
├── web/                                 # demo web statis (source)
│   ├── index.html
│   ├── style.css
│   └── app.js
└── WEB_DEMO_URL.txt                     # status/URL demo Pages (jujur)
```

## Cara memakai dataset
- Dataset default: `data/dataset_synthetic.csv` (header + 30 baris data, `SYNTHETIC`, seed 42).
- Aplikasi memuat dataset ini saat start (atau lewat menu load).
- Record `DATA_INCOMPLETE`/`INVALID` tidak dihitung skornya dan tidak masuk ranking.

## Demo web (GitHub Pages)
- Source demo: `web/` (juga disalin ke `docs/` untuk opsi publish GitHub Pages).
- URL/status: lihat `WEB_DEMO_URL.txt`.
- **Batasan penting:** demo web memakai HTML/CSS/JavaScript statis; bukan eksekusi binary C++17. Logika JS mencerminkan rumus C++17 dan diuji parity (lihat `TEST_PARITY.md`).

### Cara dosen mengakses
1. Buka URL di `WEB_DEMO_URL.txt` (jika status VERIFIED). Cukup browser, tanpa login.
2. Klik **Muat dataset default (30)**, lalu **Hitung M1/M2/S + Ranking**.
3. Coba cari ID (mis. `K03-002`) dan cari jenis (`B3`), serta tambah record invalid/incomplete untuk melihat status.

### Jika URL belum VERIFIED
Demo tetap bisa dicoba lokal:

```bash
cd web
python3 -m http.server 8000
# buka http://localhost:8000
```

## Formula singkat
- **M1** = 0.50*Jenis + 0.30*Kontaminasi(COST) + 0.20*Karakteristik.
- **M2** = 0.40*Bahaya(ordinal 0-4: 0/25/50/75/100) + 0.35*PotensiDaurUlang(BENEFIT) + 0.25*Volume(URGENCY).
- **S** = 0.50*M1 + 0.50*M2.
- BENEFIT: `100*(x-min)/(max-min)`. COST: `100*(max-x)/(max-min)`. `max==min` => 50.
- Normalisasi min-max dihitung pada record `VALID` dalam dataset/skenario yang sama.

## Troubleshooting
- **`g++`/`make` tidak ada:** install toolchain C++ di Codespaces (biasanya sudah tersedia).
- **Build gagal:** jalankan `make clean && make build` lalu lihat pesan error; pastikan C++17.
- **Dataset tidak termuat:** pastikan path `data/dataset_synthetic.csv` dan header sesuai.
- **Skor tidak muncul:** jalankan menu hitung M1/M2/S dulu; record non-VALID tidak diberi skor.
- **Demo web tidak sinkron angka:** cek `TEST_PARITY.md` dan pastikan `web/app.js` = `docs/app.js`.
- **GitHub Pages belum aktif:** perlu izin/persetujuan publikasi; lihat `WEB_DEMO_URL.txt` dan `PROGRESS.md` (status `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`/`NOT VERIFIED`).

## Bukti & dokumen
- `docs/test_plan.md` + `docs/logs/stage10_*.log` (pengujian tahap 10).
- `docs/validation_report.md` + `docs/logs/stage11_validation.log` (validasi tahap 11).
- `docs/technical_report.md`, `docs/demo_guide.md`, `docs/rps_mapping.md`.
- `TEST_PARITY.md` (parity C++17 vs web JS).

## Privasi & keamanan
- Tidak ada data pribadi/nyata.
- Tidak ada token/password/API key/secret yang disimpan di repo.
- Jangan commit file sensitif; audit sebelum publish.

Rama Aluzia Angkasa (2609020046)
Kirana Shafa Nabila (26090620047)
