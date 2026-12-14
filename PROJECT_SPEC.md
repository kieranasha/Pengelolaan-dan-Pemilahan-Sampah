# PROJECT_SPEC.md — K03 Pengelolaan dan Pemilahan Sampah

> Dokumen spesifikasi proyek untuk tahap Praktik 01. Dokumen ini **tidak memulai coding fitur**.
> Sumber: `00_README.md` dan `01_analisis_spesifikasi.md`. Tidak ditemukan file workbook data dictionary
> atau dokumen pembagian kelompok terpisah di workspace; definisi indikator diambil dari spesifikasi
> kelompok yang tertanam pada `01_analisis_spesifikasi.md`.

## 1. Identitas proyek

| Item | Nilai |
|---|---|
| Kelompok | K03 |
| Tema | Pengelolaan dan pemilahan sampah |
| Modul | M1-Pengelolaan dan M2-Prioritas |
| Formula skor akhir | `S = 0.50 * M1 + 0.50 * M2` |
| Bahasa implementasi utama | C++17 (`g++`, standard library) |
| Bentuk aplikasi | Console/menu teks modular + demo web statis sebagai antarmuka uji |
| Dataset | Tepat 30 record sintetis, seluruhnya fiktif, seed default `42` |
| Sifat | Simulasi pembelajaran UAS; **bukan** kebijakan resmi, standar keselamatan, atau rekomendasi profesional |

## 2. Masalah

Pengelolaan sampah memerlukan cara administratif untuk mengelompokkan catatan sampah yang beragam,
menilai kualitas pemilahan, dan menyusun prioritas penanganan. Tanpa struktur data dan perhitungan
yang konsisten, data yang tidak lengkap atau tidak valid mudah tercampur dengan data valid sehingga
prioritas menjadi bias. Proyek ini menyediakan simulasi console yang:

- menyimpan dan mengelola record sampah sintetis dalam linked list manual,
- memvalidasi kelengkapan dan rentang data sebelum dinilai,
- menghitung skor indikator M1 dan M2 sesuai rubrik yang ditetapkan,
- mengurutkan dan mencari record secara manual, serta
- menampilkan ranking hanya dari record berstatus `VALID`.

## 3. Tujuan

1. Menghasilkan program C++17 yang dapat dikompilasi dan dijalankan di GitHub Codespaces.
2. Menerapkan enam materi RPS secara bermakna: Sorting manual, Searching manual, Pointer,
   Linked List manual, Stack LIFO manual, dan Call Stack.
3. Menerapkan formula dan bobot K03 tanpa mengubah bobot.
4. Menjaga integritas data melalui status `VALID`, `DATA_INCOMPLETE`, dan `INVALID`.
5. Menyediakan dokumentasi, pengujian, dan bukti hasil yang jujur (`PASS`/`FAIL`/`NOT RUN`).
6. Menyediakan demo web statis sebagai parity check terhadap perilaku inti C++17, bukan pengganti C++17.

## 4. Aktor

| Aktor | Peran |
|---|---|
| Operator/Mahasiswa | Menjalankan menu console, menambah/mengubah/menghapus record sintetis, menghitung skor, melihat ranking, mencari, menyimpan/memuat, dan melihat riwayat aktivitas. |
| Dosen/Penilai | Memeriksa source C++17, dokumentasi, bukti pengujian, `PROGRESS.md`, `TEST_PARITY.md`, dan demo web. |
| Pengembang (OpenCode) | Menulis kode, dokumentasi, pengujian, dan menjalankan perintah build/test sesuai batas tahap. |

## 5. Ruang lingkup

**Termasuk:**
- Aplikasi console C++17 dengan menu teks.
- Dataset sintetis tepat 30 record, seed default `42`, dapat direproduksi.
- CRUD record melalui singly linked list manual.
- Perhitungan M1, M2, dan skor akhir `S`.
- Selection Sort manual untuk ranking dan Linear Search manual untuk pencarian.
- Stack LIFO manual untuk riwayat aktivitas/undo sederhana.
- Save/load CSV transactional.
- Dokumentasi metode, algoritma, data dictionary, pengujian, dan demo web statis.

**Tidak termasuk (non-fitur):**
- Instruksi penanganan limbah B3/berbahaya atau klaim keselamatan nyata.
- Rekomendasi kebijakan, klinis, agronomi, atau lingkungan yang bersifat resmi.
- Database, server, API berbayar, hosting berbayar, atau layanan berlangganan.
- Login/autentikasi pengguna dan data pribadi nyata.
- Penggantian algoritma manual dengan `std::sort`, `std::find`, `std::list`, atau `std::stack`.
- Demo web sebagai pengganti implementasi algoritma C++17; GitHub Pages tidak menjalankan binary C++17.
- Aplikasi produksi pengelolaan sampah.

## 6. Fitur inti

1. **Manajemen data:** tambah, tampil, ubah, hapus, cari, hitung jumlah record.
2. **Validasi & status:** klasifikasi `VALID` / `DATA_INCOMPLETE` / `INVALID`.
3. **Perhitungan M1:** jenis sampah, tingkat kontaminasi, karakteristik material.
4. **Perhitungan M2:** tingkat bahaya, potensi daur ulang, volume sampah.
5. **Ranking:** hanya `VALID`, Selection Sort manual, tie-break eksplisit.
6. **Pencarian:** Linear Search manual berdasarkan ID dan satu atribut domain (kategori).
7. **Riwayat:** Stack LIFO manual untuk aktivitas/undo.
8. **Penyimpanan:** save/load CSV transactional.
9. **Dokumentasi & demo:** `docs/`, laporan, `TEST_PARITY.md`, `web/`.

## 7. Kebutuhan fungsional

| ID | Kebutuhan |
|---|---|
| FR-01 | Aplikasi menyediakan menu console untuk tambah, tampil, ubah, hapus, hitung skor, ranking, cari, riwayat, simpan, muat, dan keluar. |
| FR-02 | Record disimpan dalam singly linked list manual dengan `head`, `next`, dan pointer yang aman. |
| FR-03 | Setiap record memiliki ID unik dan field indikator sesuai data dictionary. |
| FR-04 | Aplikasi mengklasifikasikan setiap record sebagai `VALID`, `DATA_INCOMPLETE`, atau `INVALID` sebelum perhitungan. |
| FR-05 | Hanya record `VALID` yang dihitung skor akhirnya dan dimasukkan ke ranking. |
| FR-06 | Aplikasi menghitung skor tiap indikator M1/M2 memakai rubrik dan normalisasi yang ditetapkan. |
| FR-07 | Aplikasi menghitung `M1`, `M2`, lalu `S = 0.50*M1 + 0.50*M2`. |
| FR-08 | Ranking diurutkan dengan Selection Sort manual: `S` menurun, lalu `M1` menurun, lalu ID menaik. |
| FR-09 | Pencarian memakai Linear Search manual untuk ID dan kategori. |
| FR-10 | Setiap perubahan data mencatat aktivitas pada Stack LIFO manual; undo memakai `pop`. |
| FR-11 | Save/load CSV memvalidasi seluruh data ke struktur sementara sebelum mengganti data aktif. |
| FR-12 | Aplikasi menampilkan skor komponen, skor akhir, urutan, dan alasan record non-`VALID` tidak masuk ranking. |
| FR-13 | Aplikasi menangani input nonangka, pilihan menu tidak valid, string kosong, EOF, dan list kosong tanpa crash/infinite loop. |
| FR-14 | Aplikasi menyediakan alur fungsi bertingkat nyata sehingga Call Stack runtime dapat didemonstrasikan. |

## 8. Kebutuhan nonfungsional

| ID | Kebutuhan |
|---|---|
| NFR-01 | Source utama adalah C++17 dan dikompilasi dengan `g++ -std=c++17 -Wall -Wextra -pedantic`. |
| NFR-02 | Hanya memakai standard library C++17; tanpa dependency eksternal berbayar. |
| NFR-03 | Dataset tepat 30 record sintetis, fiktif, seed default `42`, dapat direproduksi. |
| NFR-04 | Presisi internal dipertahankan; skor ditampilkan 2 desimal; pembulatan tidak dilakukan sebelum agregasi. |
| NFR-05 | Algoritma wajib diimplementasikan manual; dilarang memakai pengganti STL untuk sorting, searching, list, dan stack. |
| NFR-06 | Program modular, mudah dibaca, dan mudah diuji per fungsi. |
| NFR-07 | Tidak ada memory leak, dangling pointer, double free, atau akses tanpa pemeriksaan `nullptr`. |
| NFR-08 | Tidak ada token, password, API key, secret, atau data pribadi nyata di repository. |
| NFR-09 | Semua pekerjaan menggunakan layanan gratis; jika kuota/akses gratis tidak pasti, FULL STOP. |
| NFR-10 | Build/test hanya dilaporkan berdasarkan eksekusi nyata dan log bukti. |
| NFR-11 | Perubahan file minimal, terfokus pada tahap, dan tidak menimpa pekerjaan lama tanpa membaca. |
| NFR-12 | Demo web statis konsisten dengan perilaku inti C++17 dan diuji melalui test vector parity. |

## 9. Input–Proses–Output

| Tahap | Isi |
|---|---|
| **Input** | Pilihan menu; record sampah sintetis (ID, jenis sampah, kontaminasi %, karakteristik material, tingkat bahaya 0–4, potensi daur ulang %, volume kg/hari); file CSV untuk load. |
| **Proses** | Parsing/validasi field → penetapan status → perhitungan skor indikator M1/M2 → agregasi M1/M2 → skor akhir `S` → Selection Sort untuk ranking → Linear Search untuk pencarian → pencatatan riwayat Stack → save/load. |
| **Output** | Tabel record dan status; skor komponen M1/M2; skor akhir 2 desimal; ranking hanya `VALID`; hasil pencarian; riwayat aktivitas; file CSV tersimpan; pesan error/validasi; dokumentasi dan bukti pengujian. |

## 10. Data dictionary indikator (disalin dari spesifikasi K03, bobot tidak diubah)

### 10.1 Tabel indikator

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Jenis sampah | 50% | kategori | CATEGORY | Organik=100; anorganik dapat didaur ulang=75; residu=25; B3=0 untuk pemilahan umum; bukan prosedur penanganan B3 |
| M1 | Tingkat kontaminasi | 30% | % | COST | Kontaminasi lebih rendah mendapat skor lebih tinggi; normalisasi COST |
| M1 | Karakteristik material | 20% | kategori | CATEGORY | Mudah terurai=100; dapat didaur ulang=80; residu=30; berbahaya=0 untuk alur pemilahan umum |
| M2 | Tingkat bahaya | 40% | level 0–4 | URGENCY | Level 0–4 = 0, 25, 50, 75, 100; simulasi, bukan keselamatan nyata |
| M2 | Potensi daur ulang | 35% | % | BENEFIT | Persentase lebih tinggi mendapat skor lebih tinggi |
| M2 | Volume sampah | 25% | kg/hari | URGENCY | Volume lebih besar mendapat skor urgensi lebih tinggi |

**Total bobot M1:** 50% + 30% + 20% = **100%**.
**Total bobot M2:** 40% + 35% + 25% = **100%**.

### 10.2 Field record minimal

| Field | Tipe | Rentang/nilai | Dipakai untuk |
|---|---|---|---|
| `id` | string | unik, tidak kosong | identitas, pencarian, tie-break |
| `jenis_sampah` | kategori | `ORGANIK`, `ANORGANIK_DAUR_ULANG`, `RESIDU`, `B3` | M1: jenis sampah |
| `kontaminasi_persen` | number | 0–100 | M1: tingkat kontaminasi |
| `karakteristik_material` | kategori | `MUDAH_TERURAI`, `DAPAT_DIDAUR_ULANG`, `RESIDU`, `BERBAHAYA` | M1: karakteristik material |
| `tingkat_bahaya` | integer | 0–4 | M2: tingkat bahaya |
| `potensi_daur_ulang_persen` | number | 0–100 | M2: potensi daur ulang |
| `volume_kg_per_hari` | number | > 0 | M2: volume sampah |

Field konteks sintetis lain (misalnya label sumber/lokasi fiktif) boleh ditambahkan pada tahap
generator, tetapi tidak boleh mengubah bobot atau indikator. Semua record harus sintetis.

### 10.3 Catatan domain khusus

Kategori B3/berbahaya hanya label simulasi pembelajaran. Proyek **tidak** memberi instruksi
penanganan limbah berbahaya. Fokus pada klasifikasi dan prioritas administratif.

## 11. Aturan konversi skor (disalin dari spesifikasi K03)

- **BENEFIT:** `score = 100 * (x - min) / (max - min)`.
- **COST:** `score = 100 * (max - x) / (max - min)`.
- **URGENCY:** diperlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, tetapkan skor **50** untuk seluruh record indikator tersebut dan jelaskan.
- **Ordinal urgency level 0–4:** 0, 25, 50, 75, 100.
- **Ordinal cost level 0–4:** 100, 75, 50, 25, 0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama.
  Jangan membandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori memakai rubrik eksplisit per kelompok. Kategori yang belum didefinisikan harus dilaporkan
  sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

### 11.1 Rubrik kategori eksplisit

| Indikator | Nilai kategori | Skor |
|---|---|---:|
| Jenis sampah | Organik | 100 |
| Jenis sampah | Anorganik dapat didaur ulang | 75 |
| Jenis sampah | Residu | 25 |
| Jenis sampah | B3 (pemilahan umum) | 0 |
| Karakteristik material | Mudah terurai | 100 |
| Karakteristik material | Dapat didaur ulang | 80 |
| Karakteristik material | Residu | 30 |
| Karakteristik material | Berbahaya (alur pemilahan umum) | 0 |

### 11.2 Pemetaan perhitungan indikator

| Indikator | Metode | Keterangan |
|---|---|---|
| Jenis sampah | Rubrik kategori langsung | Arah CATEGORY |
| Tingkat kontaminasi | Min–maks COST atas record pada dataset/skenario | Semakin rendah kontaminasi, semakin tinggi skor |
| Karakteristik material | Rubrik kategori langsung | Arah CATEGORY |
| Tingkat bahaya | Rubrik ordinal langsung 0/25/50/75/100 | Level 0–4 sesuai rubrik eksplisit |
| Potensi daur ulang | Min–maks BENEFIT | Semakin tinggi persentase, semakin tinggi skor |
| Volume sampah | Min–maks BENEFIT/URGENCY | Volume lebih besar = urgensi lebih tinggi |

## 12. Agregasi dan formula akhir

Untuk setiap modul:

```
M = Σ((bobot_indikator / 100) × skor_indikator_0_100)
```

- `M1 = 0.50*skor_jenis + 0.30*skor_kontaminasi + 0.20*skor_karakteristik`
- `M2 = 0.40*skor_bahaya + 0.35*skor_daur_ulang + 0.25*skor_volume`
- `S = 0.50*M1 + 0.50*M2`

Aturan:
- Formula akhir hanya diterapkan setelah M1 dan M2 valid.
- Skor indikator dan modul disimpan tanpa pembulatan; tampilan 2 desimal.
- M1/M2/skor akhir tidak dihitung untuk record `DATA_INCOMPLETE` atau `INVALID`.

## 13. Status record

| Status | Definisi | Perlakuan |
|---|---|---|
| `VALID` | Semua field wajib ada, dapat diparse, berada pada rentang yang sah, kategori dikenali, ID unik. | Dihitung skornya dan boleh masuk ranking. |
| `DATA_INCOMPLETE` | Ada field wajib yang kosong, `null`, `NA`, atau "tidak diketahui". | **Tidak** diberi skor 0; tidak dihitung, tidak diranking; alasan dicatat. |
| `INVALID` | Field ada tetapi tidak dapat diparse, di luar rentang, negatif/bernilai nol pada field yang melarang, kategori tidak dikenal, atau ID duplikat. | Tidak dihitung, tidak diranking; alasan dicatat. |

Aturan tambahan:
- Jika suatu record memiliki kekurangan sekaligus nilai tidak sah, status `INVALID` dilaporkan
  (lebih menentukan) dengan alasan yang menyebutkan keduanya.
- Hanya `VALID` yang masuk ranking akhir.
- Dataset utama berisi tepat 30 record `VALID`. Fixture incomplete/invalid, bila dibuat, dipisahkan
  dari dataset utama atau ditandai eksplisit.
- Kategori tak dikenal tidak boleh diberi angka default secara diam-diam.

## 14. Pemetaan enam materi RPS ke fungsi aplikasi

| Materi RPS | Implementasi manual yang diwajibkan | Fungsi aplikasi nyata (rencana) | Bukti yang harus ada |
|---|---|---|---|
| Sorting manual | Selection Sort | `selectionSortByFinalScore()` dipanggil oleh `buildRanking()`/`showRanking()`; mengurutkan record `VALID` dengan tie-break `S` desc, `M1` desc, `ID` asc. | Source Selection Sort manual, trace, test urutan terbalik/seri. |
| Searching manual | Linear Search | `linearSearchById()` dan `linearSearchByCategory()` dipanggil menu "cari". | Source Linear Search manual, test ditemukan/tidak ditemukan. |
| Pointer | Pointer C++ | `Candidate*`, `Node* head`, `Node* next`; `findNodeById()` mengembalikan pointer; update/hapus melalui pointer dengan cek `nullptr`. | Source pointer, penjelasan alamat konseptual, test list kosong/satu/banyak. |
| Linked List manual | Singly linked list | `insertNode()`, `traverseList()`, `findNodeById()`, `updateNode()`, `deleteNode()` (awal/tengah/akhir), `countNodes()`, `clearList()`. | Source list manual tanpa `std::list`, test semua posisi delete. |
| Stack LIFO manual | Stack array/node | `ActivityStack::push()`, `pop()`, `peek()`, `isEmpty()` untuk riwayat aktivitas/undo; LIFO ditunjukkan. | Source stack manual tanpa `std::stack`, test push/pop/peek/overflow/underflow. |
| Call Stack | Pemanggilan fungsi bertingkat nyata (bukan struct palsu) | Alur `main() -> mainMenu() -> showRanking() -> buildRanking() -> calculateScores() -> calculateM1()/calculateM2()`. | Dokumentasi masuk/keluar fungsi sebagai Call Stack runtime, demonstrasi alur. |

Catatan: pemetaan ini adalah rencana untuk tahap desain/implementasi berikutnya. Tahap 01 tidak
menulis source code aplikasi.

## 15. Asumsi dan interpretasi yang perlu disetujui

1. **Tingkat bahaya:** rubrik tabel menyebut langsung `Level 0–4 = 0,25,50,75,100`, sehingga dipakai
   pemetaan ordinal langsung dan bukan min–maks. Ini adalah rubrik eksplisit yang lebih spesifik.
2. **Cakupan min–maks:** dataset utama berisi 30 record `VALID`, sehingga normalisasi kontaminasi,
   potensi daur ulang, dan volume dihitung atas 30 record tersebut. Jika fixture non-`VALID` dipakai,
   normalisasi dihitung hanya atas record `VALID` dan jumlahnya dicatat agar tidak mencemari skala.
3. **Nama field/kategori:** nama teknis pada tabel field minimal dapat diselaraskan pada tahap
   generator tanpa mengubah makna, satuan, arah, rubrik, atau bobot indikator.
4. **`max == min`:** skor 50 untuk seluruh record indikator tersebut, dengan penjelasan pada output/dokumentasi.
5. **B3/berbahaya:** hanya label klasifikasi simulasi; tidak ada instruksi penanganan berbahaya.

Asumsi ini harus dikonfirmasi sebelum simulasi final. Jika ada konflik dengan data dictionary resmi,
data dictionary resmi yang menang dan perbedaan dicatat.

## 16. Risiko dan mitigasi

| Risiko | Dampak | Mitigasi |
|---|---|---|
| Normalisasi `max == min` | Pembagian nol / skor tidak terdefinisi | Aturan skor 50 dan unit test kasus rentang nol. |
| Kategori tidak dikenal | Angka default diam-diam | Klasifikasi `DATA_INCOMPLETE`/`INVALID`, bukan skor default. |
| Data invalid masuk ranking | Ranking bias | Filter status sebelum agregasi/ranking; tampilkan alasan pengecualian. |
| Memory leak/dangling pointer | Crash/undefined behavior | Destructor/clear, cek `nullptr`, uji delete semua posisi. |
| Input nonangka/EOF | Infinite loop/crash | Validasi input, tangani EOF, uji menu. |
| Penggunaan STL terlarang | Tidak memenuhi RPS | Code review + pengujian; dilarang `std::sort/find/list/stack` sebagai pengganti. |
| Pembulatan terlalu dini | Skor tidak konsisten | Simpan presisi internal; format 2 desimal hanya saat tampil. |
| Ketidaksesuaian web vs C++ | Parity gagal | Test vector parity minimal 5 di `TEST_PARITY.md`. |
| Kuota Big Pickle/Codespaces habis | Pekerjaan terhenti | FULL STOP, simpan progres, laporkan; tanpa retry/upgrade. |
| Publikasi tanpa izin | Pelanggaran privasi/kebijakan | Tidak push/ubah visibility/Pages tanpa persetujuan eksplisit. |
| Data pribadi/nyata | Pelanggaran etika | Hanya data sintetis fiktif; audit sebelum publikasi. |

## 17. Batasan

- Hanya OpenCode dengan model Big Pickle; dilarang provider/model lain atau fallback.
- Hanya layanan gratis (GitHub, Codespaces, Pages); dilarang billing/upgrade/kartu kredit.
- Jika akses gratis/kuota tidak pasti: **FULL STOP**, simpan progres, laporkan.
- C++17 adalah implementasi utama; Python tidak boleh menjadi implementasi/generator/validator utama.
- Dataset tepat 30 record sintetis, seed default `42`.
- Bobot, formula, dan rubrik tidak boleh diubah.
- Tidak boleh menaruh secret/token/credential di repository.
- GitHub Pages tidak menjalankan C++17; demo web hanya antarmuka uji.
- Tidak boleh mengklaim `PASS` tanpa bukti eksekusi; gunakan `PASS`, `FAIL`, atau `NOT RUN`.
- Satu prompt per tahap; jangan melompati urutan.

## 18. Acceptance criteria

- [ ] `PROJECT_SPEC.md`, `AGENTS.md`, dan `PROGRESS.md` tersedia dan konsisten dengan K03.
- [ ] Bobot M1 = 50/30/20 (total 100%) dan M2 = 40/35/25 (total 100%), tidak berubah.
- [ ] Formula `S = 0.50*M1 + 0.50*M2` tercatat dan dipakai pada tahap implementasi.
- [ ] Aturan BENEFIT/COST/URGENCY, ordinal, kategori, dan `max == min` tercatat.
- [ ] Status `VALID`, `DATA_INCOMPLETE`, `INVALID` terdefinisi; hanya `VALID` diranking.
- [ ] Enam materi RPS terpetakan ke fungsi aplikasi nyata.
- [ ] Program C++17 berhasil dikompilasi dengan `g++ -std=c++17 -Wall -Wextra -pedantic`.
- [ ] Dataset tepat 30 record sintetis, seed `42`, tanpa identitas nyata.
- [ ] Enam materi algoritma tampak pada source dan bukti demonstrasi.
- [ ] Tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` sebagai pengganti implementasi manual.
- [ ] Skor internal presisi, tampilan 2 desimal, tanpa pembulatan sebelum agregasi.
- [ ] Record `DATA_INCOMPLETE`/`INVALID` tidak dihitung dan tidak masuk ranking.
- [ ] Seleksi Sort memakai tie-break `S` desc, `M1` desc, `ID` asc.
- [ ] Save/load CSV transactional dan lolos uji round-trip.
- [ ] Dokumentasi, laporan teknis, `PROGRESS.md`, dan `TEST_PARITY.md` lengkap dengan hasil aktual.
- [ ] `TEST_PARITY.md` memuat minimal 5 test vector pembanding dengan hasil aktual.
- [ ] Demo web statis tersedia dan tidak diklaim sebagai eksekusi C++17.
- [ ] Tidak ada secret/data pribadi di repository.
- [ ] Persetujuan publikasi diperoleh sebelum push/Pages; jika tidak, `PUBLISH_BLOCKED` dicatat.
- [ ] `WEB_DEMO_URL.txt` hanya menyatakan URL aktif jika sudah diuji tanpa login.
