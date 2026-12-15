# Tahap 09 — Stack LIFO, riwayat/undo, dan file handling CSV

Dokumen ini mencatat implementasi, perilaku, batasan, dan bukti pengujian tahap 09 untuk
K03 Pengelolaan dan Pemilahan Sampah. Fokus tahap ini adalah Stack manual, riwayat aktivitas,
undo sederhana, serta penyimpanan dan pemuatan CSV yang aman.

## 1. File yang terlibat

| File | Peran |
|---|---|
| `src/activity_stack.hpp`, `src/activity_stack.cpp` | Stack LIFO manual berkapasitas tetap 100, operasi push/pop/peek, status kosong/penuh, dan data aktivitas. |
| `src/csv_loader.hpp`, `src/csv_loader.cpp` | Save CSV atomic, load CSV transactional, parser ber-quoting, escaping, dan pesan error per baris. |
| `src/main.cpp` | Integrasi riwayat untuk tambah/ubah/hapus/muat/simpan, menu riwayat, undo, muat CSV, dan simpan CSV. |
| `tests/test_stack_csv.cpp` | 83 pemeriksaan Stack, overflow/underflow, round-trip save/load, escaping, atomic save, dan error load. |
| `Makefile` | `src/activity_stack.cpp` masuk core; target `test_stack_csv` dan sanitizer. |
| `docs/logs/stage09_*.log` | Bukti build, test, sanitizer, pengujian khusus Stack/CSV, dan demo aplikasi. |

## 2. Stack manual dan aturan LIFO

`ActivityStack` adalah struktur data aplikasi, bukan pembungkus `std::stack`.

```
ActivityStack:
    items[100] : Activity
    top_       : jumlah elemen, awal 0
    kapasitas  : 100 tetap
```

Operasi manual:

| Operasi | Perilaku | Kompleksitas |
|---|---|---:|
| `push` | Menolak jika `top_ == 100` (overflow); data lama tidak berubah. | O(1) |
| `pop` | Menolak jika kosong (underflow); mengembalikan entri teratas dan menghapusnya. | O(1) |
| `peek` | Mengembalikan pointer ke entri teratas atau `nullptr` jika kosong. | O(1) |
| `isEmpty` / `isFull` | Memeriksa jumlah elemen terhadap 0 dan kapasitas. | O(1) |
| `fromTop(offset)` | Membaca entri ke-`offset` dari atas untuk menampilkan riwayat tanpa mengubah stack. | O(1) |
| `clear` | Mengosongkan seluruh slot aktif. | O(n) untuk `n` entri aktif |

Entri aktivitas menyimpan jenis aksi, teks aksi, detail, data `before`/`after` untuk undo
tambah/ubah/hapus, serta snapshot `beforeAll` untuk undo muat. Dengan cara ini undo memakai
entri paling atas, sesuai LIFO.

## 3. Riwayat dan undo yang terintegrasi

| Aksi berhasil | Entri yang di-push | Efek undo |
|---|---|---|
| Tambah record | `TAMBAH`, ID, data setelah tambah | Hapus record dengan ID tersebut. |
| Ubah record | `UBAH`, ID lama -> ID baru, data sebelum dan sesudah | Kembalikan record ke data sebelum perubahan. |
| Hapus record | `HAPUS`, ID, data sebelum dihapus | Append kembali record yang dihapus. |
| Muat CSV berhasil | `MUAT`, path dan jumlah record, snapshot seluruh list sebelum load | Ganti list aktif dengan snapshot sebelum load. |
| Simpan CSV berhasil | `SIMPAN`, path dan jumlah record | Tidak ada perubahan data; entri di-pop tanpa mengubah list. |

Contoh LIFO nyata dari demo aplikasi:

```
[TOP] 1. HAPUS - ID K03-031
      2. UBAH - ID K03-031 -> K03-031
      3. TAMBAH - ID K03-031
```

Urutan undo adalah HAPUS, lalu UBAH, lalu TAMBAH. Jika stack penuh, push ditolak dan aplikasi
menampilkan peringatan; data utama tetap tersimpan. Jika stack kosong, undo menampilkan pesan
underflow.

## 4. Perbedaan Stack data aplikasi dan Call Stack runtime

- **Stack data aplikasi** (`ActivityStack`) adalah objek yang sengaja dibuat untuk menyimpan
  riwayat aksi. Isinya dikendalikan oleh kode aplikasi melalui `push`, `pop`, `peek`, dan
  `isEmpty`. Menu 9 menampilkan isi stack ini dan menu 14 melakukan undo dari entri teratas.
- **Call Stack runtime** adalah mekanisme otomatis compiler/runtime saat fungsi saling memanggil.
  Frame fungsi masuk saat `[CALL]` dan keluar saat `[RETURN]`; urutan keluar bersifat LIFO alami.
  Implementasi ini tidak membuat struktur `CallStack` palsu. Trace runtime dapat dilihat pada
  menu 6 melalui rantai nyata `showRanking -> buildRanking -> selectionSortByPriority`.
- Keduanya sama-sama LIFO, tetapi berbeda pemilik dan tujuan: `ActivityStack` menyimpan riwayat
  data aplikasi, sedangkan Call Stack menyimpan frame eksekusi fungsi.

## 5. Format dan keamanan penyimpanan CSV

- Header tetap:
  `id,jenis_sampah,kontaminasi_persen,karakteristik_material,tingkat_bahaya,potensi_daur_ulang_persen,volume_kg_per_hari,data_origin,seed`.
- Save hanya diizinkan bila list tidak kosong dan **seluruh** record berstatus `VALID`.
  Jika ada record `DATA_INCOMPLETE`/`INVALID`, save dibatalkan dan ID pertama yang bermasalah
  dilaporkan.
- File ditulis ke `path + ".tmp"`, diperiksa, lalu diganti ke path tujuan dengan `std::rename`.
  Jika membuka/menulis/menutup/rename gagal, file sementara dihapus dan file tujuan lama
  dipertahankan.
- Escaping konsisten: field yang mengandung koma, tanda kutip, atau newline ditulis dalam tanda
  kutip; tanda kutip di dalam field digandakan.
- Nilai `double` ditulis dengan `std::numeric_limits<double>::max_digits10` agar presisi internal
  tidak hilang saat round-trip. Karena itu file hasil save dapat menulis `2` untuk nilai `2.00`;
  tampilan aplikasi tetap memakai 2 desimal.
- Metadata `data_origin=SYNTHETIC` dan `seed=42` dipertahankan sesuai dataset sintetis proyek.
- Skor M1/M2/S tidak disimpan; skor dihitung ulang dari data mentah setelah load.

## 6. Pemuatan CSV transactional

1. File dibuka dan seluruh isi dibaca. File tidak ditemukan, kosong, atau gagal dibaca dilaporkan.
2. Parser mengenali field ber-quoting, escaped quote, dan newline di dalam quoted field.
3. Header harus tepat 9 kolom sesuai urutan baku.
4. Setiap baris harus memiliki 9 field, `data_origin=SYNTHETIC`, seed bilangan bulat, status
   `VALID`, dan ID unik.
5. Semua record dimasukkan ke `CandidateList` sementara. List aktif hanya diganti setelah seluruh
   baris lolos.
6. Jika satu baris gagal, nomor baris dan alasan dilaporkan; list aktif lama tetap utuh.

Load manual menerima jumlah record berapa pun selama semua `VALID`; load dataset awal saat aplikasi
dibuka tetap mensyaratkan tepat 30 record. Fixture `DATA_INCOMPLETE`/`INVALID` tetap ditolak pada
mode strict.

## 7. Integrasi menu

| Menu | Perilaku tahap 09 |
|---:|---|
| 9 | Menampilkan riwayat dari entri teratas, jumlah, kapasitas, dan penanda `[TOP]`. |
| 10 | Meminta path CSV (default dataset), load transactional, dan mencatat `MUAT` bila berhasil. |
| 11 | Meminta path tujuan (default `data/dataset_hasil.csv`), save atomic, dan mencatat `SIMPAN`. |
| 14 | Undo entri teratas; aksi TAMBAH/UBAH/HAPUS/MUAT dipulihkan, SIMPAN hanya di-pop. |

## 8. Bukti pengujian

| Perintah | Hasil aktual |
|---|---|
| `make clean && make build` | Exit 0, tanpa warning. **PASS**. |
| `make test` | Enam binary test; **340 PASS, 0 FAIL** (84 + 25 + 52 + 55 + 41 + 83). **PASS**. |
| `make test-asan` | Enam binary dengan `-fsanitize=address,undefined`; **340 PASS, 0 FAIL**; tidak ada laporan ASan/UBSan. **PASS**. |
| `./test_stack_csv` | **83 PASS, 0 FAIL** untuk Stack, overflow/underflow, round-trip, atomic save, dan error load. **PASS**. |
| Demo `./app` | Riwayat 3 entri LIFO; undo HAPUS/UBAH/TAMBAH berhasil; simpan 30 record; muat 30 record; undo MUAT memulihkan 30 record. **PASS**. |
| Pencarian `std::stack`, `std::sort`, `std::find`, `std::list` | Tidak ada kecocokan di `src/` dan `tests/`. **PASS**. |

Cakupan test utama:

- Stack kosong: `isEmpty`, `peek`, `fromTop`, dan pop underflow.
- Push tiga entri, peek/fromTop, lalu pop berurutan C-B-A sesuai LIFO.
- Kapasitas 100: push ke-101 ditolak sebagai overflow, data teratas tetap, pop membuka ruang,
  dan `clear` mengosongkan.
- Save/load round-trip tiga record, termasuk ID berisi koma, kutip, dan newline; seluruh field
  dibandingkan tanpa pembulatan.
- Save menolak list kosong dan record non-`VALID`; file target lama tetap dapat dimuat.
- Path tulis tidak valid menghasilkan error yang jelas.
- Load menangani file tidak ada, kosong, header salah, tanda kutip tidak ditutup, field kurang,
  ID duplikat, dan record non-`VALID`; seluruh kegagalan mempertahankan data aktif.

## 9. Batasan yang tersisa

- Kegagalan fisik saat menulis (misalnya disk penuh di tengah penulisan) sudah ditangani di kode,
  tetapi belum dipaksa dalam test karena sulit dibuat deterministik di lingkungan ini.
- Save selalu menulis metadata `seed=42`; nilai seed asal tidak disimpan di `Candidate`.
- Load manual tidak membatasi jumlah record agar hasil save dengan jumlah berbeda tetap dapat
  diuji; aturan tepat 30 record tetap diberlakukan saat aplikasi memuat dataset awal.
- Riwayat tidak dipersistenkan ke file; stack hanya hidup selama proses aplikasi berjalan.
