# Integrasi Skor Akhir dan Ranking Final — Tahap 08

Dokumen ini mencatat integrasi M1, M2, skor akhir `S`, menu console, dan ranking final K03.
Formula dan bobot tidak diubah dari `PROJECT_SPEC.md`.

## 1. Formula dan bobot

```text
M1 = 0.50*skor_jenis + 0.30*skor_kontaminasi + 0.20*skor_karakteristik
M2 = 0.40*skor_bahaya + 0.35*skor_daur_ulang + 0.25*skor_volume
S  = 0.50*M1 + 0.50*M2
```

- Bobot M1 berjumlah 100%, bobot M2 berjumlah 100%, dan bobot akhir 50/50 berjumlah 100%.
- Perhitungan memakai `double` tanpa pembulatan internal; tampilan memakai 2 desimal.

## 2. Urutan integrasi

`calculateAllScores()` menjalankan urutan berikut:

1. Mengosongkan `skorAkhir` dan `scored` lama, lalu menghitung jumlah record `VALID` awal.
2. Menjalankan `calculateM1ForValidRecords()`.
3. Menjalankan `calculateM2ForValidRecords()`.
4. Memberi `S` hanya kepada record yang masih `VALID` dan memiliki `m1Calculated` serta
   `m2Calculated`.
5. Record `VALID` yang komponennya tidak lengkap tidak diberi skor default; status dan alasannya
   dipertahankan/diperbarui agar terlihat sebagai tidak masuk ranking.

Record `DATA_INCOMPLETE` dan `INVALID` tetap berada di linked list untuk ditampilkan, tetapi tidak
mendapat `S` dan tidak masuk ranking.

## 3. Aturan ranking final

- Kandidat ranking: `status == VALID && scored == true`.
- Urutan: `S` menurun, lalu `M1` menurun, lalu `ID` menaik.
- Sorting tetap memakai Selection Sort manual dan komparator manual.
- Ranking menampilkan urutan, `ID`, `S`, `M1`, dan `M2`.
- Record yang tidak masuk ranking ditampilkan pada bagian terpisah bersama status dan alasan,
  misalnya `DATA_INCOMPLETE` karena field M1 kosong atau `INVALID` karena level bahaya di luar 0–4.
- Display detail record juga menampilkan seluruh skor indikator, `M1`, `M2`, dan `S`.

## 4. Call Stack runtime

Alur pemanggilan nyata pada menu skor/ranking:

```text
main
  -> mainMenu
     -> showRankingMenu
        -> calculateAllScores
           -> calculateM1ForValidRecords
              -> calculateM1
           -> calculateM2ForValidRecords
              -> calculateM2
        -> showRanking
           -> buildRanking
              -> selectionSortByPriority
                 -> priorityComesBefore (dipanggil berulang)
```

`showRanking` dan `buildRanking` menulis trace `[CALL]`/`[RETURN]` saat trace diaktifkan. Ini adalah
pemanggilan fungsi bertingkat nyata, bukan struktur Call Stack buatan.

## 5. Menu terintegrasi tahap 08

| Pilihan | Fungsi |
|---:|---|
| 1 | Tampilkan semua record beserta komponen skor dan status |
| 2 | Tambah record |
| 3 | Ubah record (memasukkan kembali seluruh field, termasuk ID) |
| 4 | Hapus record |
| 5 | Hitung semua skor: M1, M2, lalu `S` |
| 6 | Hitung ulang skor dan tampilkan ranking final + Call Stack trace |
| 7 | Cari record berdasarkan ID dengan Linear Search |
| 8 | Cari record berdasarkan jenis sampah dengan Linear Search |
| 9 | Riwayat aktivitas; disediakan sebagai stub karena Stack LIFO masuk tahap 09 |
| 10 | Muat ulang dataset CSV |
| 11 | Simpan dataset; disediakan sebagai stub karena file handling masuk tahap 09 |
| 12 | Jumlah record |
| 13 | Peta pointer linked list (debug) |
| 0 | Keluar |

Input menu nonangka, string kosong, pilihan di luar menu, EOF, dan list kosong ditangani tanpa crash
atau infinite loop.

## 6. Contoh hasil dataset

| ID | M1 | M2 | S |
|---|---:|---:|---:|
| K03-001 | 82.90 | 33.95 | 58.43 |
| K03-002 | 100.00 | 35.20 | 67.60 |
| K03-003 | 18.50 | 45.00 | 31.75 |
| K03-004 | 9.00 | 40.00 | 24.50 |

Ranking final dataset 30 record menempatkan `K03-002` di urutan pertama dengan `S=67.60`; urutan
ke-30 adalah `K03-009` dengan `S=20.86`.

## 7. Bukti pengujian

- `make build`: PASS, tanpa warning.
- `make test`: 84 + 25 + 52 + 55 + 41 = **257 pemeriksaan, 0 gagal**.
- `make test-asan`: **257 pemeriksaan, 0 gagal**, tanpa laporan AddressSanitizer/UBSan.
- `tests/test_scoring.cpp`: 41 pemeriksaan formula, eligibility, list kosong, `max == min`, dataset,
  pengecualian non-`VALID`, alasan eksklusi, dan kalkulasi ulang.
- Log: `docs/logs/stage08_tests.log`, `docs/logs/stage08_e2e.log`,
  `docs/logs/stage08_eof_empty.log`.

## 8. Batasan

- Riwayat aktivitas dan simpan dataset baru berupa menu stub; implementasi penuh masuk tahap 09.
- `statusReason` lama pada record yang berhasil diskor tidak dibersihkan otomatis; dataset all-`VALID`
  saat ini tidak terdampak.
- Normalisasi tetap dilakukan di antara record dalam satu dataset/skenario, bukan lintas kelompok.
- Render penuh flowchart Mermaid masih `NOT RUN` karena `mmdc` tidak tersedia.

## 9. Lokasi kode

| Bagian | Lokasi |
|---|---|
| Formula `S` dan batch integrasi | `src/scoring.hpp`, `src/scoring.cpp` |
| Ranking final dan alasan eksklusi | `src/ranking.cpp` |
| Menu dan tampilan skor | `src/main.cpp` |
| Test integrasi | `tests/test_scoring.cpp` |
| Target build/test | `Makefile` |
