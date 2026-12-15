# Panduan Demo 8–12 Menit — K03

**Tujuan:** memperlihatkan aplikasi C++17, enam materi RPS, perhitungan M1/M2/S, ranking, penyimpanan,
dan demo web statis secara jujur dan terukur.  
**Durasi target:** 10–11 menit.  
**Prasyarat:** Codespace terbuka di root repository, `g++` dan `make` tersedia.

> Tips: siapkan dua terminal — satu untuk build/run C++, satu untuk menjalankan demo web. Jangan
> menampilkan token atau data pribadi. Jelaskan bahwa data sintetis/fiktif.

## Persiapan sebelum mulai (di luar durasi)

```bash
cd /workspaces/Pengelolaan-dan-Pemilahan-Sampah
make clean && make build
```

Buka `web/index.html` di tab browser (atau `python3 -m http.server 8000` dari folder `web/`).
Pastikan terminal cukup tinggi agar ranking terlihat.

## 0:00–1:00 — Pembukaan dan konteks

Yang disampaikan:

- Kelompok **K03**, studi kasus pengelolaan/pemilahan sampah.
- Dataset **30 record sintetis**, seed 42; bukan data nyata.
- Program utama **C++17 console**; demo web hanya antarmuka statis, bukan backend C++.
- Formula: `S = 0.50×M1 + 0.50×M2`; hanya record `VALID` yang dihitung.
- Peringatan: label B3/berbahaya hanya simulasi administratif, bukan instruksi keselamatan.

Tunjukkan sekilas struktur folder: `src/`, `tests/`, `data/`, `web/`, `docs/`.

## 1:00–2:00 — Build bersih

```bash
make clean && make build
```

Yang disampaikan:

- Compiler `g++`, standar **C++17**, warning ketat `-Wall -Wextra -pedantic`.
- Build sukses tanpa warning; binary `app` dihasilkan.
- Tidak ada dependency eksternal atau layanan berbayar.

Bukti pendukung: `docs/logs/stage12_final_build.log` (PASS).

## 2:00–3:00 — Load 30 data dan lihat record

```bash
./app
```

Aplikasi otomatis memuat `data/dataset_synthetic.csv` dan menampilkan:

```text
Dataset dimuat: 30 record.
```

Tekan:

```text
12      → Jumlah record: 30
1       → tampilkan semua record (cukup tunjukkan 2–3 record pertama)
```

Yang disampaikan:

- ID `K03-001`–`K03-030`, seluruhnya `VALID`.
- Field kosong akan menjadi `DATA_INCOMPLETE`, bukan 0.
- Nilai di luar rentang/kategori tak dikenal menjadi `INVALID`.
- Hanya `VALID` yang dihitung dan masuk ranking.

## 3:00–4:30 — CRUD, validasi, linked list, dan pointer

### Tambah record valid (menu 2)

```text
2
TST-001
ORGANIK
10
MUDAH_TERURAI
1
80
25
```

Harapan: `Record ditambahkan. Status: VALID`.

### Tambah record incomplete (menu 2)

```text
2
TST-002
ORGANIK

MUDAH_TERURAI
1
80
25
```

(Kontaminasi dikosongkan.) Harapan: record diterima dengan status **`DATA_INCOMPLETE`**, bukan skor 0.

### Tambah record invalid (menu 2)

```text
2
TST-003
ORGANIK
10
MUDAH_TERURAI
5
80
25
```

Bahaya `5` di luar rentang 0–4. Harapan: status **`INVALID`** dengan alasan.

### Cari, ubah, hapus, undo (menu 7/3/4/14)

```text
7
TST-001          → detail record
3
TST-001
TST-001
ANORGANIK_DAUR_ULANG
20
DAPAT_DIDAUR_ULANG
2
60
40
4
TST-003          → hapus record invalid
9                → riwayat LIFO: HAPUS di TOP
14               → undo HAPUS, TST-003 kembali
```

Yang disampaikan:

- ID unik; duplikat ditolak.
- Linked list manual menyimpan `Node* next`; pointer dipakai nyata, bukan indeks array.
- Riwayat memakai **Stack LIFO**; undo mengambil entri teratas.

### Peta pointer (menu 13)

```text
13
```

Tunjukkan alamat `head`, setiap `node`, dan `next`. Ini bukti pointer/linked list manual.

## 4:30–6:00 — Hitung M1/M2/S

```text
5
```

Harapan (dataset awal):

```text
Skor akhir (S) dihitung: 30 dari 30 record VALID.
M1 terhitung: 30/30; M2 terhitung: 30/30.
Rentang kontaminasi VALID: 0.00 s.d. 100.00 %
Rentang potensi daur ulang VALID: 0.00 s.d. 100.00 %
Rentang volume VALID: 1.00 s.d. 500.00 kg/hari
```

Cari record kunci:

```text
7
K03-001     → M1 82.90; M2 33.95; S 58.43
7
K03-002     → M1 100.00; M2 35.20; S 67.60
7
K03-004     → M1 9.00; M2 40.00; S 24.50
```

Yang disampaikan:

- M1: jenis 50%, kontaminasi COST 30%, karakteristik 20%.
- M2: bahaya ordinal 40%, potensi BENEFIT 35%, volume URGENCY 25%.
- `max == min` → skor indikator 50.
- Tidak ada pembulatan sebelum agregasi; tampilan 2 desimal.
- Record `DATA_INCOMPLETE`/`INVALID` tidak mendapat skor default.

## 6:00–7:30 — Sorting manual, ranking, dan Call Stack

```text
6
```

Harapan:

- Perhitungan ulang M1/M2/S lalu ranking.
- Trace Call Stack runtime:

```text
[CALL] showRanking
[CALL]   buildRanking
[CALL]     selectionSortByPriority
[RETURN]     selectionSortByPriority
[RETURN]   buildRanking
[RETURN] showRanking
```

- Ranking 30 record `VALID`, urut `S` desc → `M1` desc → `ID` asc.
- Peringkat 1: **K03-002** (`S=67.60`).
- Peringkat 30: **K03-009** (`S=20.86`).
- Bagian “Record tidak masuk ranking” menampilkan status/alasan (jika ada record non-`VALID`).

Yang disampaikan:

- Selection Sort **manual** menukar seluruh `Candidate`; tidak memakai `std::sort`.
- Trace berasal dari pemanggilan fungsi bertingkat nyata, bukan struktur `CallStack` palsu.
- Sorting dan Call Stack adalah dua materi berbeda.

## 7:30–8:30 — Searching manual

```text
7
K03-002          → ditemukan (Linear Search ID)
7
TIDAK-ADA        → pesan tidak ditemukan
8
ORGANIK          → record pertama jenis ORGANIK = K03-002
8
B3               → ditemukan record B3 pertama
```

Yang disampaikan:

- Linear Search melakukan traversal `Node* next` dari `head`.
- Match pertama dikembalikan; target tidak ditemukan → `nullptr`.
- Tidak memakai `std::find`.

## 8:30–9:30 — Stack LIFO, save, load, undo

```text
9                → riwayat aktivitas (TOP = terbaru)
11
/tmp/opencode/demo_k03.csv     → simpan 30+ record
12                             → jumlah record
10
/tmp/opencode/demo_k03.csv     → muat kembali (transactional)
14                             → undo MUAT (memulihkan snapshot sebelum load)
9                              → riwayat setelah undo
```

Yang disampaikan:

- Save **atomic**: file sementara lalu rename; menolak record non-`VALID`.
- Load **transactional**: data aktif hanya diganti bila seluruh baris valid.
- Riwayat/undo memakai Stack LIFO manual berkapasitas 100.
- Call Stack runtime (menu 6) berbeda dari Stack aktivitas (menu 9/14).

## 9:30–10:30 — Demo web statis

Di browser, buka `web/index.html`, lalu:

1. Klik **Muat dataset default (30)** — tunjukkan 30 baris dan status `VALID`.
2. Pada form tambah, isi ID `WEB-001`, kontaminasi kosong, lalu submit → status
   **`DATA_INCOMPLETE`**.
3. Tambah lagi dengan jenis `SAMPAH_CAMPUR` → status **`INVALID`**.
4. Klik **Hitung M1/M2/S + Ranking** → tunjukkan nilai K03-001/K03-002 sama dengan C++, ranking
   peringkat 1 K03-002, dan bagian record tidak masuk ranking.
5. Cari ID `K03-002` dan jenis `ORGANIK`.
6. Hapus `WEB-001` (tombol Hapus) → record hilang; hitung ulang.

Yang disampaikan:

- Demo web adalah HTML/CSS/JS statis; **bukan** eksekusi binary C++17.
- Logika JS mencerminkan C++17; 11 vector parity lulus (`TEST_PARITY.md`).
- Dataset ditanam di `app.js`, tanpa fetch jaringan dan tanpa layanan eksternal.
- URL publik: lihat `WEB_DEMO_URL.txt`. Saat ini **NOT VERIFIED** sampai publikasi disetujui dan
  diuji tanpa login; jangan menyebut URL aktif sebelum terverifikasi.

## 10:30–11:30 — Bukti, keterbatasan, dan penutup

Tunjukkan ringkas:

- `make test` → **340 PASS, 0 FAIL**.
- `make test-asan` → **340 PASS**, tanpa laporan sanitizer.
- `docs/logs/stage12_validation.log` → dataset 30 record, 30 ID unik, semua `VALID`.
- `TEST_PARITY.md` → 11 vector, hasil C++ dan web identik.
- `docs/final_audit.md` → audit secret bersih, tanpa dependency berbayar.

Sampaikan keterbatasan:

- Data sintetis 30 record; bukan bukti empiris/kausal/keselamatan.
- Skor hanya berlaku untuk dataset/skenario yang sama.
- Label B3/berbahaya hanya simulasi administratif.
- Uji UI web di browser belum dijalankan pada lingkungan ini (NOT RUN); parity logika sudah diuji
  via Node.
- Publikasi GitHub Pages menunggu persetujuan eksplisit; tidak ada URL palsu.

Tutup dengan menanyakan kesiapan pertanyaan.

## Perintah pemulihan cepat

Jika ada langkah yang gagal saat demo:

```bash
# Kembali ke kondisi awal
make clean && make build
./app          # dataset dimuat otomatis dari data/dataset_synthetic.csv
```

Jika data web berubah, klik **Reset ke data awal**. Jika hasil web tampak berbeda, muat ulang
dataset lalu bandingkan dengan `TEST_PARITY.md`.
