# Implementasi M1 (Jenis, Kontaminasi, Karakteristik)

Dokumen ini mencatat implementasi tahap 06 untuk modul M1 pada aplikasi K03.
M1 hanya menghitung tiga indikator; M2 dan skor akhir `S` baru dihitung pada
tahap 07.

## Formula dan bobot

```text
M1 = 0.50 * skor_jenis
   + 0.30 * skor_kontaminasi
   + 0.20 * skor_karakteristik
```

Bobot tetap `50/30/20` dan berjumlah 100%. Konstanta bobot berada di
`src/m1.hpp`, dengan `static_assert` agar totalnya tetap 100. Skor indikator
disimpan sebagai `double` tanpa pembulatan; pembulatan dua desimal hanya
dilakukan saat ditampilkan.

## Mapping jenis sampah (BENEFIT)

| `jenis_sampah` | Skor |
|---|---:|
| `ORGANIK` | 100 |
| `ANORGANIK_DAUR_ULANG` | 75 |
| `RESIDU` | 25 |
| `B3` | 0 |

Kategori lain ditolak tanpa nilai default. `B3` hanya label simulasi; aplikasi
tidak memberikan instruksi penanganan bahan berbahaya.

## Mapping karakteristik material (BENEFIT)

| `karakteristik_material` | Skor |
|---|---:|
| `MUDAH_TERURAI` | 100 |
| `DAPAT_DIDAUR_ULANG` | 80 |
| `RESIDU` | 30 |
| `BERBAHAYA` | 0 |

`SULIT_TERURAI` tidak termasuk rubrik/data dictionary resmi. Whitelist validasi
di `src/model.cpp:22` sudah diselaraskan menjadi empat kategori resmi, sehingga
record dengan `SULIT_TERURAI` menjadi `INVALID`. Fungsi M1 juga menolak kategori
ini bila dipanggil langsung. Dataset aktual tidak memuat `SULIT_TERURAI`.

## Normalisasi COST kontaminasi

Kontaminasi adalah indikator COST: semakin rendah, semakin baik.

```text
skor_kontaminasi = 100 * (max_kontaminasi - nilai)
                   / (max_kontaminasi - min_kontaminasi)
```

- `min_kontaminasi` dan `max_kontaminasi` dihitung dari record `VALID` yang
  dapat diskor dalam satu dataset.
- Record yang tidak dapat diskor (field kosong/kategori tak dikenal) tidak
  dimasukkan ke rentang.
- Jika `max == min`, skor kontaminasi = `50.00` sesuai aturan normalisasi.
- Dataset 30 record saat ini memiliki rentang kontaminasi `0..100`.

## Penanganan data tidak lengkap/tidak valid

`calculateM1ForValidRecords` bekerja dua tahap:

1. Menghitung rentang kontaminasi dari record `VALID` yang input M1-nya lengkap
   dan kategorinya dikenal.
2. Menghitung M1 untuk setiap record `VALID`.

Jika perhitungan gagal:

- field wajib kosong: status menjadi `DATA_INCOMPLETE`;
- jenis/karakteristik tak dikenal: status menjadi `INVALID`;
- tidak ada skor default dan `m1Calculated` tetap `false`.

Record non-`VALID` tidak dihitung dan skor M1 lamanya dibersihkan.

## Contoh perhitungan dataset

| ID | Jenis | Kontaminasi | Karakteristik | Skor jenis | Skor kontam. | Skor kar. | M1 |
|---|---|---:|---|---:|---:|---:|---:|
| K03-001 | ANORGANIK_DAUR_ULANG | 2% | DAPAT_DIDAUR_ULANG | 75 | 98 | 80 | 82.90 |
| K03-002 | ORGANIK | 0% | MUDAH_TERURAI | 100 | 100 | 100 | 100.00 |
| K03-003 | RESIDU | 100% | RESIDU | 25 | 0 | 30 | 18.50 |
| K03-004 | B3 | 70% | BERBAHAYA | 0 | 30 | 0 | 9.00 |

Contoh manual: `ORGANIK`, kontaminasi 50 pada rentang 0..100, karakteristik
`RESIDU` menghasilkan `0.50*100 + 0.30*50 + 0.20*30 = 71.00`.

Contoh `max == min`: dua record dengan kontaminasi 25 menghasilkan skor
kontaminasi 50; `ORGANIK`/`MUDAH_TERURAI` menghasilkan
`0.50*100 + 0.30*50 + 0.20*100 = 85.00`.

## Lokasi kode

- `src/m1.hpp`: konstanta bobot, tipe hasil, deklarasi fungsi.
- `src/m1.cpp:56`: `scoreJenisSampah`.
- `src/m1.cpp:71`: `scoreKarakteristikMaterial`.
- `src/m1.cpp:87`: `normalizeCostScore`.
- `src/m1.cpp:94`: `calculateM1` untuk satu record.
- `src/m1.cpp:118`: `calculateM1ForValidRecords` untuk satu dataset.
- `src/main.cpp:275`: menu 11 untuk menghitung M1.
- `src/main.cpp:72`: tampilan skor M1 pada detail record.

## Bukti pengujian

`tests/test_m1.cpp` memeriksa 52 hal: seluruh mapping, kategori tak dikenal,
normalisasi COST, `max == min`, presisi internal, field kosong, status non-valid,
record tak dapat diskor, integrasi 30 record dataset, dan kalkulasi ulang.

Hasil aktual:

- `make build`: PASS tanpa warning.
- `make test`: 84 + 25 + 52 = 161 pemeriksaan, 0 gagal.
- `make test-asan`: 161 pemeriksaan, 0 gagal.
- Log: `docs/logs/stage06_tests.log`, `docs/logs/stage06_m1_demo.log`.

## Batasan tahap 06

- `skorAkhir` dan `m2` masih `0.00`; ranking setelah menu 11 terurut berdasarkan
  `M1` melalui tie-break, bukan skor akhir final.
- Integrasi penuh M1 + M2 + `S` serta validasi ranking final dilakukan pada
  tahap 07–08.
