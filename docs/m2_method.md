# Implementasi M2 (Bahaya, Potensi Daur Ulang, Volume)

Dokumen ini mencatat implementasi tahap 07 untuk modul M2 pada aplikasi K03.
M2 hanya menghitung tiga indikator prioritas. Skor akhir
`S = 0.50*M1 + 0.50*M2` baru dihitung pada tahap 08.

## Formula dan bobot

```text
M2 = 0.40 * skor_bahaya
   + 0.35 * skor_daur_ulang
   + 0.25 * skor_volume
```

Bobot tetap `40/35/25` dan berjumlah 100%. Konstanta berada di `src/m2.hpp`
dengan `static_assert` agar totalnya tetap 100. Skor indikator disimpan sebagai
`double` tanpa pembulatan; pembulatan dua desimal hanya dilakukan saat tampil.

## Indikator dan konversi

| Indikator | Sumber | Satuan | Arah | Bobot | Metode |
|---|---|---|---:|---:|---|
| Tingkat bahaya | `tingkat_bahaya` | level 0–4 | URGENCY | 40% | Ordinal langsung `0/25/50/75/100` |
| Potensi daur ulang | `potensi_daur_ulang_persen` | % | BENEFIT | 35% | Min–maks `0..100` |
| Volume sampah | `volume_kg_per_hari` | kg/hari | URGENCY | 25% | Min–maks `1..500` |

`tingkat_bahaya` memakai ordinal langsung, bukan min–maks:

| Level | Skor |
|---:|---:|
| 0 | 0 |
| 1 | 25 |
| 2 | 50 |
| 3 | 75 |
| 4 | 100 |

`B3`/`BERBAHAYA` hanya label simulasi pembelajaran; aplikasi tidak memberikan
instruksi penanganan limbah berbahaya.

## Normalisasi BENEFIT/URGENCY

Potensi daur ulang dan volume diperlakukan sebagai BENEFIT/URGENCY: nilai lebih
besar memberi skor lebih tinggi.

```text
skor = 100 * (nilai - min) / (max - min)
```

- `min` dan `max` dihitung dari record `VALID` yang dapat diskor dalam satu
  dataset.
- Record dengan field kosong/tidak valid tidak masuk rentang dan tidak diskor.
- Jika `max == min`, skor indikator = `50.00` untuk seluruh record pada
  indikator tersebut, sesuai aturan normalisasi.
- Dataset 30 record saat ini memiliki potensi `0..100` dan volume `1..500`.

## Validasi input M2

`tingkat_bahaya`, `potensi_daur_ulang_persen`, dan `volume_kg_per_hari` wajib
ada untuk menghitung M2. Nilai di luar ketentuan berikut dianggap `INVALID`:

- bahaya harus bilangan bulat `0..4`;
- potensi harus finite dan `0..100`;
- volume harus finite dan `> 0`; aplikasi memakai batas validasi proyek
  `1..500` kg/hari, sesuai rentang dataset/data dictionary.

`calculateM2ForValidRecords` bekerja dua tahap:

1. Membersihkan skor M2 lama dan menghitung rentang potensi/volume dari record
   `VALID` yang dapat diskor.
2. Menghitung M2 untuk setiap record `VALID`.

Jika gagal:

- field kosong: status menjadi `DATA_INCOMPLETE`;
- nilai di luar rentang: status menjadi `INVALID`;
- tidak ada skor default dan `m2Calculated` tetap `false`.

Perhitungan M2 tidak menghapus hasil M1; M1 dan M2 dihitung independen.

## Contoh perhitungan dataset

| ID | Bahaya | Potensi | Volume | Skor bahaya | Skor daur ulang | Skor volume | M2 |
|---|---:|---:|---:|---:|---:|---:|---:|
| K03-001 | 0 | 95% | 15 kg/hari | 0 | 95 | 2.8056 | 33.95 |
| K03-002 | 0 | 100% | 5 kg/hari | 0 | 100 | 0.8016 | 35.20 |
| K03-003 | 2 | 0% | 500 kg/hari | 50 | 0 | 100 | 45.00 |
| K03-004 | 4 | 0% | 1 kg/hari | 100 | 0 | 0 | 40.00 |

Contoh manual: bahaya level 3 (`75`), potensi `75` pada rentang `0..100`
(`75`), volume `60` pada rentang `10..110` (`50`) menghasilkan
`0.40*75 + 0.35*75 + 0.25*50 = 68.75`.

Contoh `max == min`: potensi 40 dan volume 50 pada seluruh record, dengan
bahaya level 2, menghasilkan skor `50/50/50` dan
`M2 = 0.40*50 + 0.35*50 + 0.25*50 = 50.00`.

## Lokasi kode

- `src/m2.hpp`: konstanta bobot, tipe hasil, deklarasi fungsi.
- `src/m2.cpp:66`: `scoreTingkatBahaya`.
- `src/m2.cpp:74`: `normalizeBenefitScore`.
- `src/m2.cpp:81`: `calculateM2` untuk satu record.
- `src/m2.cpp:106`: `calculateM2ForValidRecords` untuk satu dataset.
- `src/main.cpp:305`: menu 12 untuk menghitung M2.
- `src/main.cpp:83`: tampilan skor M2 pada detail record.

## Bukti pengujian

`tests/test_m2.cpp` memeriksa 55 hal: bobot, ordinal bahaya, normalisasi
BENEFIT, `max == min`, presisi internal, batas valid, field kosong, NaN/inf,
nilai di luar rentang, batch, penandaan status, integrasi 30 record dataset,
independensi M1, dan kalkulasi ulang.

Hasil aktual:

- `make build`: PASS tanpa warning.
- `make test`: 84 + 25 + 52 + 55 = 216 pemeriksaan, 0 gagal.
- `make test-asan`: 216 pemeriksaan, 0 gagal.
- Log: `docs/logs/stage07_tests.log`, `docs/logs/stage07_m2_demo.log`.

## Batasan tahap 07

- `skorAkhir` dan `S` masih `0.00`; ranking setelah menu 11/12 masih memakai
  tie-break M1, bukan skor akhir final.
- Integrasi M1 + M2 + `S`, validasi ranking final, dan tampilan ranking final
  dilakukan pada tahap 08.
- `statusReason` pada record yang berhasil diskor tidak dibersihkan otomatis;
  belum berdampak pada dataset all-`VALID`.
