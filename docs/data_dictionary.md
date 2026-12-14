# Data Dictionary — Dataset Sintetis K03

> Proyek: **K03 — Pengelolaan dan Pemilahan Sampah**
> Berkas: `data/dataset_synthetic.csv`
> Generator: `tools/generate_data.cpp` (C++17)
> Jumlah record: **tepat 30**, seluruhnya sintetis dan fiktif.
> Seed default: **42**; `data_origin=SYNTHETIC`.

## 1. Ringkasan dataset

| Item | Nilai |
|---|---|
| Jumlah record | 30 |
| Format | CSV dengan header, pemisah koma |
| Seed default | 42 |
| Data origin | `SYNTHETIC` |
| Status record utama | Seluruhnya `VALID` |
| ID | `K03-001` sampai `K03-030`, unik |
| Presisi keluaran | 2 desimal untuk field numerik |
| Baris data | 30 data + 1 header = 31 baris file |

Dataset utama tidak memuat record `DATA_INCOMPLETE` atau `INVALID`. Fixture untuk pengujian status,
bila diperlukan, harus dipisahkan dari dataset utama dan ditandai eksplisit.

## 2. Skema kolom

| Kolom | Tipe | Satuan | Rentang/nilai | Keterangan |
|---|---|---|---|---|
| `id` | string | — | `K03-001`–`K03-030` | ID unik; kunci pencarian dan tie-break. |
| `jenis_sampah` | kategori | — | `ORGANIK`, `ANORGANIK_DAUR_ULANG`, `RESIDU`, `B3` | Indikator M1 jenis sampah. |
| `kontaminasi_persen` | number | % | 0–100 | Indikator M1 tingkat kontaminasi; arah COST. |
| `karakteristik_material` | kategori | — | `MUDAH_TERURAI`, `DAPAT_DIDAUR_ULANG`, `RESIDU`, `BERBAHAYA` | Indikator M1 karakteristik material. |
| `tingkat_bahaya` | integer | level | 0–4 | Indikator M2 tingkat bahaya; ordinal URGENCY. |
| `potensi_daur_ulang_persen` | number | % | 0–100 | Indikator M2 potensi daur ulang; arah BENEFIT. |
| `volume_kg_per_hari` | number | kg/hari | > 0; observed 1,00–500,00 | Indikator M2 volume sampah; URGENCY. |
| `data_origin` | string | — | `SYNTHETIC` | Penanda data sintetis, bukan data nyata. |
| `seed` | integer | — | `42` pada default | Seed generator; konsisten untuk reproduksi. |

Kategori `B3` dan `BERBAHAYA` hanya label simulasi pembelajaran. Dataset dan aplikasi tidak memberikan
instruksi penanganan limbah berbahaya.

## 3. Distribusi dan pola pembangkitan

### 3.1 Kuota kategori jenis sampah

Kuota kategori ditetapkan agar semua kategori terwakili, lalu urutannya diacak dengan seed:

| Kategori | Jumlah |
|---|---:|
| `ORGANIK` | 9 |
| `ANORGANIK_DAUR_ULANG` | 8 |
| `RESIDU` | 8 |
| `B3` | 5 |
| **Total** | **30** |

### 3.2 Distribusi kondisional per kategori

Nilai indikator dibangkitkan **setelah** kategori ditentukan, sehingga variabel tidak independen
sepenuhnya. Distribusi normal dipotong (clamp) ke rentang kategori; volume memakai distribusi
lognormal dipotong agar lebih realistis condong ke nilai kecil/menengah.

| Kategori | Karakteristik material | Kontaminasi (%) | Bahaya (0–4) | Potensi daur ulang (%) | Volume (kg/hari) |
|---|---|---|---|---|---|
| `ORGANIK` | 80% `MUDAH_TERURAI`, 20% `RESIDU` | normal mean 25, sd 10, clamp 5–45 | uniform 0–1 | normal mean 58, sd 12, clamp 30–85 | lognormal median 120, sigma 0.50, clamp 10–400 |
| `ANORGANIK_DAUR_ULANG` | 85% `DAPAT_DIDAUR_ULANG`, 15% `RESIDU` | normal mean 14, sd 6, clamp 2–28 | uniform 0–1 | normal mean 82, sd 7, clamp 60–95 | lognormal median 80, sigma 0.50, clamp 5–300 |
| `RESIDU` | 90% `RESIDU`, 10% `DAPAT_DIDAUR_ULANG` | normal mean 68, sd 12, clamp 45–90 | uniform 1–2 | normal mean 10, sd 7, clamp 0–25 | lognormal median 60, sigma 0.50, clamp 5–250 |
| `B3` | 85% `BERBAHAYA`, 15% `RESIDU` | normal mean 45, sd 12, clamp 20–70 | uniform 3–4 | normal mean 4, sd 3, clamp 0–10 | lognormal median 20, sigma 0.60, clamp 1–100 |

### 3.3 Record batas (edge cases)

Empat record pertama dari setiap kategori setelah pengacakan diberi nilai batas yang tetap dan sah:

| ID | Kategori | Nilai batas | Tujuan |
|---|---|---|---|
| `K03-001` | `ANORGANIK_DAUR_ULANG` | kontaminasi 2,00; potensi 95,00; bahaya 0; volume 15,00 | mendekati batas bawah kontaminasi dan bahaya, potensi tinggi |
| `K03-002` | `ORGANIK` | kontaminasi 0,00; potensi 100,00; bahaya 0; volume 5,00 | batas minimum kontaminasi/bahaya dan maksimum potensi |
| `K03-003` | `RESIDU` | kontaminasi 100,00; potensi 0,00; bahaya 2; volume 500,00 | batas maksimum kontaminasi/volume dan minimum potensi |
| `K03-004` | `B3` | kontaminasi 70,00; potensi 0,00; bahaya 4; volume 1,00 | bahaya maksimum, potensi minimum, volume minimum |

Record lain dibangkitkan secara probabilistik. Nilai ekstrem ini memudahkan pengujian normalisasi,
ranking, dan tampilan dua desimal pada tahap berikutnya.

## 4. Hubungan antarvariabel yang sengaja dibangun

Hubungan berikut adalah **karakteristik skenario sintetis**, bukan bukti empiris atau kausalitas:

- `ORGANIK` cenderung mudah terurai, kontaminasi rendah–sedang, bahaya rendah, potensi daur ulang
  menengah–tinggi, dan volume relatif besar.
- `ANORGANIK_DAUR_ULANG` cenderung memiliki kontaminasi rendah, potensi daur ulang tinggi, bahaya
  rendah, dan karakteristik dapat didaur ulang.
- `RESIDU` cenderung memiliki kontaminasi tinggi, potensi daur ulang rendah, bahaya rendah–sedang,
  dan karakteristik residu.
- `B3` cenderung memiliki bahaya tinggi, potensi daur ulang rendah, dan volume relatif kecil;
  kategorinya hanya simulasi administratif.

Kontaminasi, potensi daur ulang, dan volume tidak dibangkitkan sebagai variabel acak independen.
Nilai masing-masing bergantung pada kategori dan dipotong ke rentang yang konsisten.

## 5. Reproduksi

Perintah kompilasi dan pembangkitan:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data
```

Seed dapat diberikan sebagai argumen opsional:

```bash
./generate_data 42
```

Dengan seed yang sama dan algoritma yang sama, isi file dihasilkan ulang identik. Verifikasi
reproduksi dilakukan dengan membandingkan hash file setelah dua kali pembangkitan.

Generator melakukan validasi mandiri sebelum menulis file:

- tepat 30 record;
- ID unik;
- semua kategori jenis dan karakteristik valid;
- nilai berada pada rentang yang sah dan finite;
- `data_origin=SYNTHETIC` dan `seed` konsisten;
- variasi indikator cukup untuk pengujian.

## 6. Asumsi

1. Dataset utama berisi 30 record `VALID`; tidak ada data kosong atau nilai tidak sah.
2. Nilai numerik ditulis dengan 2 desimal. Pembulatan ini adalah presisi dataset, bukan pembulatan
   skor indikator sebelum agregasi.
3. Normalisasi min–maks pada tahap skor dihitung dari 30 record `VALID` ini dalam satu skenario.
4. Kategori B3/berbahaya hanya label simulasi; tidak ada instruksi penanganan berbahaya.
5. Nama kategori menggunakan kode huruf besar agar mudah diparse dan dipetakan ke rubrik.

## 7. Keterbatasan

- Data seluruhnya sintetis dan tidak merepresentasikan kondisi lapangan, warga, atau instansi nyata.
- Distribusi dan hubungan antarvariabel dirancang untuk latihan algoritma, bukan untuk klaim
  statistik, keselamatan, lingkungan, atau kebijakan.
- Jumlah 30 record kecil sehingga statistik deskriptif tidak dapat digeneralisasi.
- Nilai batas dibuat secara sengaja untuk pengujian; proporsinya tidak mencerminkan populasi nyata.
- Dataset tidak memuat record `DATA_INCOMPLETE`/`INVALID`; pengujian status memerlukan fixture
  terpisah yang ditandai eksplisit.
