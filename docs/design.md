# docs/design.md — Desain IPO, Pseudocode, Flowchart, dan Kompleksitas

> Proyek: **K03 — Pengelolaan dan Pemilahan Sampah**
> Tahap: **Praktik 02 — Desain**
> Dokumen ini hanya berisi rancangan. **Tidak ada source code aplikasi** yang ditulis pada tahap ini.
> Acuan: `PROJECT_SPEC.md`, `01_analisis_spesifikasi.md`, dan `02_desain_ipo_flowchart.md`.

## 1. Tujuan dokumen

Dokumen ini menetapkan:

1. IPO keseluruhan dan IPO per modul M1/M2.
2. Struktur data `Candidate`, `Node`, linked list, dan stack riwayat.
3. Menu aplikasi dan alur fungsi bertingkat untuk Call Stack.
4. Pseudocode validasi, perhitungan skor, sorting/ranking, searching, dan penyimpanan.
5. Flowchart Mermaid untuk alur utama, input/validasi, hitung skor, sorting/ranking, searching, dan penyimpanan.
6. Aturan validasi, status data, error handling, ranking, dan analisis kompleksitas.

Batasan yang tetap berlaku:

- C++17 dengan `g++` dan standard library; tanpa source aplikasi pada tahap 02.
- Data sintetis tepat 30 record, fiktif, seed default `42`.
- Bobot, formula, dan rubrik tidak diubah dari `PROJECT_SPEC.md`.
- Sorting, searching, linked list, dan stack diimplementasikan manual; bukan pengganti STL.
- Hanya record `VALID` yang dihitung dan masuk ranking.
- Presisi internal dipertahankan; tampilan skor 2 desimal.

## 2. Keputusan desain utama

| Keputusan | Pilihan desain | Alasan |
|---|---|---|
| Penyimpanan record aktif | Singly linked list manual (`head` dan `next`) | Memenuhi materi linked list dan pointer; CRUD eksplisit. |
| Penghitungan skor | Dua lintasan: kumpulkan min/maks, lalu hitung tiap record | Normalisasi min–maks membutuhkan populasi record `VALID`. |
| Populasi normalisasi | Record `VALID` yang sudah lolos validasi | Menghindari data rusak mengubah skala; dataset utama berisi 30 record `VALID`. |
| Tingkat bahaya | Pemetaan ordinal langsung 0/25/50/75/100 | Rubrik eksplisit pada spesifikasi. |
| Ranking | Salin record `VALID` ke array kerja, Selection Sort manual | Tidak mengubah urutan linked list sumber; mudah diuji dan ditampilkan. |
| Riwayat | Stack LIFO manual berkapasitas tetap | Menunjukkan push/pop/peek dan pemeriksaan overflow/underflow. |
| Call Stack | Pemanggilan fungsi bertingkat nyata | Bukan struktur `CallStack` palsu; didokumentasikan sebagai runtime stack. |
| Load CSV | Transactional: parse dan validasi ke list sementara | Data aktif tidak berubah bila ada satu baris gagal. |
| Save CSV | Hanya jika semua record `VALID`; tulis ke file sementara lalu ganti target | Menjaga konsistensi dengan load ketat dan mencegah file target rusak. |

## 3. IPO keseluruhan

| Komponen | Isi |
|---|---|
| **Input** | Pilihan menu; data record sintetis; file CSV untuk load; kunci pencarian ID/kategori. |
| **Proses** | Baca input → validasi dan klasifikasi status → hitung M1 → hitung M2 → hitung `S` → Selection Sort untuk ranking → Linear Search untuk pencarian → catat riwayat Stack → save/load. |
| **Output** | Daftar record + status; skor indikator; M1; M2; `S` 2 desimal; ranking hanya `VALID`; hasil pencarian; riwayat aktivitas; file CSV; pesan error/validasi. |

Alur nilai:

```
record sintetis -> validasi -> status VALID / DATA_INCOMPLETE / INVALID
VALID -> skor indikator M1 dan M2 -> M1, M2 -> S = 0.50*M1 + 0.50*M2
VALID + scored -> Selection Sort -> ranking
semua record -> Linear Search -> hasil pencarian
aksi pengguna -> ActivityStack (LIFO)
linked list + stack -> save CSV ; CSV -> load transactional
```

## 4. IPO per modul

### 4.1 Modul M1 — Pengelolaan

| Komponen | Isi |
|---|---|
| **Input** | `jenis_sampah`, `kontaminasi_persen`, `karakteristik_material` dari record `VALID`. |
| **Proses** | Rubrik kategori jenis sampah; normalisasi COST kontaminasi; rubrik kategori karakteristik; agregasi bobot 50/30/20. |
| **Output** | `skor_jenis_sampah`, `skor_kontaminasi`, `skor_karakteristik`, dan `M1`. |

Rumus:

```
M1 = 0.50*skor_jenis + 0.30*skor_kontaminasi + 0.20*skor_karakteristik
```

### 4.2 Modul M2 — Prioritas

| Komponen | Isi |
|---|---|
| **Input** | `tingkat_bahaya`, `potensi_daur_ulang_persen`, `volume_kg_per_hari` dari record `VALID`. |
| **Proses** | Ordinal bahaya 0–4; normalisasi BENEFIT potensi daur ulang; normalisasi URGENCY volume; agregasi bobot 40/35/25. |
| **Output** | `skor_bahaya`, `skor_daur_ulang`, `skor_volume`, dan `M2`. |

Rumus:

```
M2 = 0.40*skor_bahaya + 0.35*skor_daur_ulang + 0.25*skor_volume
```

### 4.3 Skor akhir

```
S = 0.50*M1 + 0.50*M2
```

`S` hanya dihitung bila status record `VALID` dan `M1`/`M2` berhasil dihitung.

## 5. Struktur data

### 5.1 `Candidate`

Rancangan field (bukan source aplikasi):

| Field | Tipe rancangan | Keterangan |
|---|---|---|
| `id` | string | ID unik, tidak kosong. |
| `jenis_sampah` | string kategori | `ORGANIK`, `ANORGANIK_DAUR_ULANG`, `RESIDU`, `B3`; string kosong = tidak diketahui. |
| `kontaminasi_persen` | double opsional | Nilai 0–100 bila ada; kosong = tidak diketahui, bukan 0. |
| `karakteristik_material` | string kategori | `MUDAH_TERURAI`, `DAPAT_DIDAUR_ULANG`, `RESIDU`, `BERBAHAYA`; string kosong = tidak diketahui. |
| `tingkat_bahaya` | int opsional | 0–4 bila ada; kosong = tidak diketahui, bukan 0. |
| `potensi_daur_ulang_persen` | double opsional | Nilai 0–100 bila ada; kosong = tidak diketahui, bukan 0. |
| `volume_kg_per_hari` | double opsional | > 0 dan finite bila ada; kosong = tidak diketahui, bukan 0. |
| `status` | enum | `VALID`, `DATA_INCOMPLETE`, `INVALID`. |
| `status_reason` | string | Alasan status untuk ditampilkan. |
| `skor_jenis` | double | Skor indikator M1. |
| `skor_kontaminasi` | double | Skor indikator M1. |
| `skor_karakteristik` | double | Skor indikator M1. |
| `skor_bahaya` | double | Skor indikator M2. |
| `skor_daur_ulang` | double | Skor indikator M2. |
| `skor_volume` | double | Skor indikator M2. |
| `m1` | double | Agregat M1. |
| `m2` | double | Agregat M2. |
| `skor_akhir` | double | `S`. |
| `scored` | bool | Penanda M1/M2/S sudah dihitung. |

Field numerik memakai nilai opsional (`std::optional` pada C++17) agar field kosong tidak pernah
disamarkan sebagai angka 0. Record non-`VALID` boleh tetap berada di linked list agar alasannya
dapat ditampilkan; record tersebut tidak dihitung dan tidak diranking.

Pseudocode struktur:

```
Candidate:
    id                      : string
    jenis_sampah            : string kategori, kosong berarti tidak diketahui
    kontaminasi_persen      : double opsional
    karakteristik_material  : string kategori, kosong berarti tidak diketahui
    tingkat_bahaya          : integer opsional 0..4
    potensi_daur_ulang_persen : double opsional
    volume_kg_per_hari      : double opsional
    status                  : VALID | DATA_INCOMPLETE | INVALID
    status_reason           : string
    skor_jenis, skor_kontaminasi, skor_karakteristik : double
    skor_bahaya, skor_daur_ulang, skor_volume      : double
    m1, m2, skor_akhir      : double
    scored                  : boolean
```

### 5.2 `Node` dan singly linked list

```
Node:
    data : Candidate
    next : pointer ke Node atau nullptr

CandidateList:
    head  : pointer ke Node atau nullptr
    count : integer
```

Operasi wajib:

| Operasi | Rancangan perilaku | Kompleksitas |
|---|---|---:|
| `insertNode` | Tambah node baru; tolak ID duplikat; perbarui `count`. | O(n) bila append di akhir, O(1) bila di kepala |
| `traverseList` | Kunjungi `head` sampai `nullptr`; tampilkan record. | O(n) |
| `findNodeById` | Kembalikan pointer node atau `nullptr`. | O(n) |
| `updateNode` | Ubah data melalui pointer; validasi ID baru agar unik. | O(n) untuk mencari, O(1) untuk ubah |
| `deleteNode` | Hapus kepala/tengah/ekor; sambungkan `next` dengan benar; `delete` node. | O(n) mencari, O(1) unlink |
| `countNodes` | Kembalikan `count` atau hitung traversal. | O(1) atau O(n) |
| `clearList` | Hapus semua node; set `head = nullptr`, `count = 0`. | O(n) |

### 5.3 `ActivityStack`

Stack LIFO manual berkapasitas tetap, misalnya 100 entri:

```
Activity:
    aksi   : string
    detail : string

ActivityStack:
    items    : array Activity berkapasitas tetap
    top      : integer, awal -1
    capacity : integer
```

Operasi: `push` (cek overflow), `pop` (cek underflow), `peek`, `isEmpty`. Semua O(1).

Stack ini adalah **struktur data aplikasi** untuk riwayat/undo. Ia berbeda dari **Call Stack runtime**
yang dibentuk otomatis oleh pemanggilan fungsi C++.

### 5.4 Ruang kerja ranking

- Kumpulkan salinan `Candidate` berstatus `VALID` dan `scored` ke array kerja.
- Selection Sort manual menukar **seluruh record** pada array kerja.
- Linked list sumber tetap menjadi pemilik data dan tidak diurutkan ulang.
- Record non-`VALID` tidak disalin; alasannya ditampilkan terpisah.

### 5.5 Penggunaan pointer

- `head` menunjuk node pertama; `nullptr` menandakan list kosong.
- `next` menghubungkan node; traversal berhenti saat `nullptr`.
- `findNodeById` mengembalikan `Node*`; pemanggil wajib memeriksa `nullptr` sebelum dereference.
- Hapus tengah: simpan `prev` dan `curr`, lalu `prev->next = curr->next`, kemudian `delete curr`.
- Hapus kepala: simpan `oldHead`, geser `head = head->next`, lalu `delete oldHead`.
- Destructor/`clearList` membebaskan seluruh node tepat satu kali untuk mencegah leak/double free.
- Tidak boleh mengembalikan pointer ke variabel lokal atau memakai pointer setelah `delete`.

## 6. Menu aplikasi

| Kode | Menu | Handler rancangan | Materi yang tampak |
|---:|---|---|---|
| 1 | Tambah record | `handleAdd()` | Linked list, pointer, validasi, Stack |
| 2 | Tampilkan semua record | `handleDisplay()` | Traversal linked list |
| 3 | Ubah record | `handleUpdate()` | Pointer, linked list, validasi, Stack |
| 4 | Hapus record | `handleDelete()` | Pointer, linked list, delete posisi, Stack |
| 5 | Hitung skor M1/M2/S | `handleCalculate()` | Call Stack, M1, M2 |
| 6 | Tampilkan ranking | `handleRanking()` | Selection Sort, Call Stack |
| 7 | Cari record | `handleSearch()` | Linear Search |
| 8 | Riwayat aktivitas / undo | `handleHistory()` | Stack LIFO |
| 9 | Simpan CSV | `handleSave()` | File handling, Stack |
| 10 | Muat CSV | `handleLoad()` | File handling transactional, validasi |
| 0 | Keluar | `handleExit()` | Clear list/stack |

Aturan menu:

- Pilihan dibaca sebagai teks, lalu diparse; input nonangka ditolak dengan pesan.
- Pilihan di luar 0–10 ditolak.
- EOF saat membaca menu diperlakukan sebagai keluar yang aman.
- List kosong tidak boleh menyebabkan crash; tampilkan pesan.
- Setiap aksi yang mengubah data mendorong entri riwayat; undo melakukan `pop`.

## 7. Alur fungsi dan Call Stack

Rantai pemanggilan nyata yang direncanakan:

```
main()
  -> runApp()
     -> mainMenu()
        -> handleRanking()
           -> showRanking()
              -> buildRanking()
                 -> calculateScores()
                    -> calculateM1()
                       -> categoryScoreJenis()
                       -> normalizeCost()
                    -> calculateM2()
                       -> ordinalUrgencyBahaya()
                       -> normalizeBenefit()
                 -> selectionSortByFinalScore()
```

Ketika `normalizeCost()` selesai, frame-nya di-pop; kendali kembali ke `calculateM1()`, lalu ke
`calculateScores()`, dan seterusnya. Urutan keluar ini adalah LIFO alami Call Stack runtime.
Dokumentasi ini **tidak** membuat struktur `CallStack` buatan.

Trace ringkas saat menu ranking dipilih:

```
push main
push runApp
push mainMenu
push handleRanking
push showRanking
push buildRanking
push calculateScores
push calculateM1
push normalizeCost
pop  normalizeCost
pop  calculateM1
...
pop  showRanking
pop  mainMenu
```

## 8. Pseudocode

### 8.1 Menu utama

```
procedure runApp():
    list = CandidateList kosong
    stack = ActivityStack kosong
    loop:
        tampilkan mainMenu()
        line = baca baris
        if EOF: break
        if line kosong: tampilkan pesan; continue
        if bukan angka: tampilkan pesan; continue
        pilihan = parse integer
        if pilihan == 0: break
        dispatch pilihan ke handler yang sesuai
        if handler gagal: tampilkan pesan; data lama tetap
    clearList(list)
    kosongkan stack
    tampilkan pesan keluar
```

### 8.2 Validasi dan klasifikasi

```
function classifyRecord(fields):
    if ada field terisi yang gagal parse:
        return INVALID, "field tidak dapat diparse"
    if ada angka di luar rentang:
        return INVALID, "nilai di luar rentang"
    if kategori terisi tetapi tidak ada di whitelist:
        return INVALID, "kategori tidak dikenal"
    if ID duplikat:
        return INVALID, "ID duplikat"
    if ada field wajib kosong, null, NA, atau "tidak diketahui", termasuk ID kosong:
        return DATA_INCOMPLETE, "field wajib tidak lengkap"
    return VALID, ""
```

Catatan: record yang sekaligus memiliki field kosong dan nilai tidak sah diklasifikasikan
`INVALID` karena pemeriksaan nilai tidak sah dilakukan lebih dulu.

Kebijakan penyimpanan record hasil klasifikasi:

- **Nilai terisi tetapi gagal diparse** atau **ID duplikat**: `INVALID`; record **tidak** dimasukkan
  ke list karena nilainya tidak dapat direpresentasikan dengan aman. Alasan ditampilkan.
- **ID kosong**: `DATA_INCOMPLETE`; pada tambah/ubah record ditolak karena ID dibutuhkan sebagai
  kunci, dan alasan ditampilkan.
- **Nilai di luar rentang** atau **kategori tak dikenal**: `INVALID`; record tetap disimpan di list
  dengan nilai apa adanya agar dapat ditampilkan dan diperbaiki.
- **Field wajib kosong/tidak diketahui selain ID**: `DATA_INCOMPLETE`; record disimpan dengan field
  opsional kosong, **bukan** nilai 0.
- Record non-`VALID` tetap dapat ditampilkan beserta alasannya, tetapi tidak dihitung dan tidak
  masuk ranking. Save hanya diizinkan bila seluruh record di list berstatus `VALID`.

### 8.3 Perhitungan M1

Fungsi M1/M2 hanya dipanggil untuk record `VALID`; seluruh field opsional dijamin terisi.

```
function calculateM1(record):
    skor_jenis = rubrikJenis(record.jenis_sampah)
    skor_kontaminasi = normalizeCost(record.kontaminasi_persen, minK, maxK)
    skor_karakteristik = rubrikKarakteristik(record.karakteristik_material)
    record.m1 = 0.50*skor_jenis + 0.30*skor_kontaminasi + 0.20*skor_karakteristik
```

### 8.4 Perhitungan M2

```
function calculateM2(record):
    skor_bahaya = ordinalBahaya(record.tingkat_bahaya)
    skor_daur_ulang = normalizeBenefit(record.potensi_daur_ulang_persen, minP, maxP)
    skor_volume = normalizeBenefit(record.volume_kg_per_hari, minV, maxV)
    record.m2 = 0.40*skor_bahaya + 0.35*skor_daur_ulang + 0.25*skor_volume
```

### 8.5 Normalisasi

```
function normalizeBenefit(x, min, max):
    if max == min: return 50
    return 100 * (x - min) / (max - min)

function normalizeCost(x, min, max):
    if max == min: return 50
    return 100 * (max - x) / (max - min)

function ordinalBahaya(level):
    tabel = [0, 25, 50, 75, 100]
    return tabel[level]
```

`min` dan `max` dihitung sekali per indikator atas record `VALID` pada dataset/skenario yang sama.
Jika `max == min`, seluruh record indikator tersebut mendapat skor 50 dan alasan dicatat.

### 8.6 Perhitungan seluruh skor

```
function calculateScores(list):
    valid = kumpulan record VALID
    if valid kosong:
        tampilkan pesan; return
    hitung min/max kontaminasi, potensi daur ulang, volume dari valid
    for each record in valid:
        calculateM1(record)
        calculateM2(record)
        record.skor_akhir = 0.50*record.m1 + 0.50*record.m2
        record.scored = true
```

### 8.7 Selection Sort dan ranking

```
function isHigherPriority(a, b):
    if abs(a.skor_akhir - b.skor_akhir) > 1e-9:
        return a.skor_akhir > b.skor_akhir
    if abs(a.m1 - b.m1) > 1e-9:
        return a.m1 > b.m1
    return a.id < b.id

function selectionSortByFinalScore(array):
    n = panjang array
    for i = 0 to n-2:
        best = i
        for j = i+1 to n-1:
            if isHigherPriority(array[j], array[best]):
                best = j
        if best != i:
            swap(array[i], array[best])

function buildRanking(list):
    array = salinan record VALID dan scored
    selectionSortByFinalScore(array)
    return array
```

Aturan tie-break: `S` menurun, lalu `M1` menurun, lalu `ID` menaik. Toleransi `1e-9` hanya untuk
membandingkan kesamaan bilangan floating point; nilai tetap disimpan tanpa pembulatan.

### 8.8 Linear Search

```
function linearSearchById(list, key):
    current = list.head
    while current != nullptr:
        if current.data.id == key:
            return current
        current = current.next
    return nullptr

function linearSearchByCategory(list, kategori):
    hasil = list kosong
    current = list.head
    while current != nullptr:
        if current.data.kategori == kategori:
            tambahkan current ke hasil
        current = current.next
    return hasil
```

### 8.9 Stack riwayat

```
function push(stack, aksi, detail):
    if stack.top + 1 >= stack.capacity:
        return GAGAL_OVERFLOW
    stack.top = stack.top + 1
    stack.items[stack.top] = Activity(aksi, detail)
    return SUKSES

function pop(stack):
    if stack.top < 0:
        return GAGAL_UNDERFLOW
    item = stack.items[stack.top]
    stack.top = stack.top - 1
    return item

function peek(stack):
    if stack.top < 0: return GAGAL_UNDERFLOW
    return stack.items[stack.top]
```

### 8.10 Simpan CSV

```
function saveCsv(path, list):
    if list kosong:
        laporkan "tidak ada data untuk disimpan"; return
    for each node:
        if node.status != VALID:
            laporkan ID dan alasan; hitung record non-VALID
    if ada record non-VALID:
        laporkan "perbaiki atau hapus record non-VALID sebelum menyimpan"; return
    buka file sementara untuk menulis
    if gagal: laporkan error; return
    tulis header
    for each node:
        tulis field dengan escaping CSV
    if ada error tulis:
        tutup dan hapus file sementara
        laporkan error; data lama tidak berubah
    else:
        tutup file
        ganti path target dengan file sementara
        push riwayat "SIMPAN"
        laporkan jumlah record tertulis
```

Escaping CSV: field yang mengandung koma, tanda kutip, atau newline ditulis di dalam tanda kutip;
tanda kutip di dalam field digandakan. Save bersifat **all-or-nothing**: file hanya ditulis bila
seluruh record `VALID`, sehingga file hasil save selalu dapat dimuat kembali oleh aturan load ketat.

### 8.11 Muat CSV transactional

```
function loadCsv(path):
    buka file; if gagal: laporkan; return
    baca header; if tidak sesuai: laporkan; return
    temp = CandidateList kosong
    lineNo = 1
    while ada baris:
        lineNo = lineNo + 1
        parse field dengan aturan escaping
        if parse gagal:
            laporkan nomor baris; batalkan seluruh load; return
        status, alasan = classifyRecord(fields)
        if status != VALID:
            laporkan nomor baris dan alasan; batalkan seluruh load; return
        if ID sudah ada di temp:
            laporkan duplikat; batalkan seluruh load; return
        tambahkan record ke temp
    if file kosong atau tidak ada record VALID:
        laporkan; batalkan; return
    clearList(list lama)
    list = temp
    push riwayat "MUAT"
```

Data aktif hanya diganti setelah **seluruh** baris lolos parsing dan validasi. Jika satu baris gagal,
list lama dipertahankan dan list sementara dibersihkan. Load bersifat **ketat**: setiap baris harus
berstatus `VALID`; file yang memuat record `DATA_INCOMPLETE`/`INVALID` ditolak secara keseluruhan.
Dengan demikian save (all-`VALID`) dan load (all-`VALID`) konsisten dan round-trip dapat diuji.

## 9. Flowchart Mermaid

### 9.1 Alur utama aplikasi

```mermaid
flowchart TD
    A["Mulai aplikasi"] --> B["Inisialisasi CandidateList kosong dan ActivityStack"]
    B --> C["mainMenu tampilkan pilihan"]
    C --> D["Baca pilihan menu"]
    D --> E{"Input EOF"}
    E -- "Ya" --> R["clearList dan kosongkan stack"]
    E -- "Tidak" --> F{"Input dapat diparse dan pilihan 0 sampai 10"}
    F -- "Tidak" --> G["Tampilkan pesan kesalahan"]
    G --> C
    F -- "Ya" --> H{"Pilihan menu"}
    H -- "1 Tambah" --> I["Alur input dan validasi"]
    H -- "2 Tampil" --> J["Traversal linked list"]
    H -- "3 Ubah" --> K["Cari node lalu alur input dan validasi"]
    H -- "4 Hapus" --> L["Cari node lalu delete dan push riwayat"]
    H -- "5 Hitung" --> M["Alur hitung skor M1 M2 dan S"]
    H -- "6 Ranking" --> N["Alur sorting dan ranking"]
    H -- "7 Cari" --> O["Alur searching"]
    H -- "8 Riwayat" --> P["Tampilkan stack dan undo LIFO"]
    H -- "9 Simpan" --> Q["Alur penyimpanan CSV"]
    H -- "10 Muat" --> T["Alur pemuatan CSV"]
    H -- "0 Keluar" --> R
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> C
    P --> C
    Q --> C
    T --> C
    R --> S["Selesai"]
```

### 9.2 Input dan validasi record

```mermaid
flowchart TD
    A["Mulai tambah atau ubah record"] --> B["Baca semua field sebagai teks"]
    B --> C{"Ada field terisi gagal parse atau ID duplikat"}
    C -- "Ya" --> D["status INVALID, tolak penyimpanan, catat alasan"]
    C -- "Tidak" --> C2{"ID kosong"}
    C2 -- "Ya" --> D2["status DATA_INCOMPLETE, tolak penyimpanan karena ID kunci"]
    C2 -- "Tidak" --> E{"Ada angka di luar rentang atau kategori tak dikenal"}
    E -- "Ya" --> F["status INVALID, simpan nilai apa adanya"]
    E -- "Tidak" --> G{"Ada field wajib kosong, null, NA, atau tidak diketahui"}
    G -- "Ya" --> H["status DATA_INCOMPLETE, simpan dengan field opsional kosong"]
    G -- "Tidak" --> I["status VALID"]
    F --> J["Simpan atau perbarui node linked list"]
    H --> J
    I --> J
    J --> K["push riwayat aktivitas"]
    K --> L["Keluarkan record non-VALID dari perhitungan dan ranking"]
    D --> L
    D2 --> L
    L --> M["Tampilkan status dan alasan"]
    M --> N["Kembali ke menu"]
```

### 9.3 Hitung skor M1, M2, dan S

```mermaid
flowchart TD
    A["Mulai hitung skor"] --> B["Kumpulkan record VALID"]
    B --> C{"Ada record VALID"}
    C -- "Tidak" --> D["Tampilkan pesan tidak ada record valid"]
    C -- "Ya" --> E["Hitung min dan max kontaminasi, potensi daur ulang, volume dari record VALID"]
    E --> F["Ambil record VALID berikutnya"]
    F --> G["Skor jenis sampah dari rubrik kategori"]
    G --> H["Skor kontaminasi COST atau 50 bila max sama dengan min"]
    H --> I["Skor karakteristik material dari rubrik kategori"]
    I --> J["Skor bahaya ordinal 0 25 50 75 100"]
    J --> K["Skor potensi daur ulang BENEFIT atau 50 bila max sama dengan min"]
    K --> L["Skor volume URGENCY atau 50 bila max sama dengan min"]
    L --> M["M1 = 0.50 jenis + 0.30 kontaminasi + 0.20 karakteristik"]
    M --> N["M2 = 0.40 bahaya + 0.35 daur ulang + 0.25 volume"]
    N --> O["S = 0.50 M1 + 0.50 M2"]
    O --> P["Simpan presisi internal dan tandai scored"]
    P --> Q{"Masih ada record VALID"}
    Q -- "Ya" --> F
    Q -- "Tidak" --> R["Selesai hitung dan kembali ke menu"]
```

### 9.4 Sorting dan ranking

```mermaid
flowchart TD
    A["Mulai ranking"] --> B["Filter record VALID dan sudah scored"]
    B --> C{"Ada record yang dapat diranking"}
    C -- "Tidak" --> D["Tampilkan pesan dan alasan record non-VALID"]
    C -- "Ya" --> E["Salin record ke array kerja"]
    E --> F["n = jumlah record"]
    F --> G{"n lebih besar dari 1"}
    G -- "Tidak" --> H["Ranking siap"]
    G -- "Ya" --> I["i = 0"]
    I --> J{"i lebih kecil dari n-1"}
    J -- "Tidak" --> H
    J -- "Ya" --> K["best = i"]
    K --> L["j = i+1"]
    L --> M{"j lebih kecil dari n"}
    M -- "Ya" --> N{"record j lebih prioritas dari best"}
    N -- "Ya" --> O["best = j"]
    N -- "Tidak" --> P["j = j+1"]
    O --> P
    P --> M
    M -- "Tidak" --> Q{"best tidak sama dengan i"}
    Q -- "Ya" --> R["swap seluruh record i dan best"]
    Q -- "Tidak" --> S["i = i+1"]
    R --> S
    S --> J
    H --> T["Tampilkan urutan, skor 2 desimal, dan alasan non-VALID"]
    T --> U["Kembali ke menu"]
```

### 9.5 Searching

```mermaid
flowchart TD
    A["Mulai cari"] --> B["Baca mode ID atau kategori dan kunci"]
    B --> C["current = head"]
    C --> D{"current bukan nullptr"}
    D -- "Tidak" --> E["Tampilkan tidak ditemukan"]
    D -- "Ya" --> F{"current cocok dengan kunci"}
    F -- "Ya" --> G["Tampilkan record dan skor bila VALID"]
    F -- "Tidak" --> H["current = current next"]
    H --> D
    G --> I{"Mode kategori dan lanjut mencari"}
    I -- "Ya" --> H
    I -- "Tidak" --> J["Kembali ke menu"]
    E --> J
```

Catatan: untuk mode ID, pencarian berhenti pada kecocokan pertama. Untuk mode kategori, traversal
dilanjutkan sampai akhir list dan semua kecocokan ditampilkan.

### 9.6 Penyimpanan dan pemuatan CSV

```mermaid
flowchart TD
    A["Mulai simpan atau muat"] --> B{"Mode"}
    B -- "Simpan" --> C["Periksa list tidak kosong dan semua record VALID"]
    C --> D{"List kosong atau ada record non-VALID"}
    D -- "Ya" --> E["Laporkan alasan dan batalkan save"]
    D -- "Tidak" --> F["Buka file sementara"]
    F --> G{"File dapat dibuka"}
    G -- "Tidak" --> H["Laporkan error tulis"]
    G -- "Ya" --> I["Tulis header dan semua record VALID dengan escaping"]
    I --> J{"Ada error tulis"}
    J -- "Ya" --> K["Hapus file sementara dan laporkan error"]
    J -- "Tidak" --> L["Tutup file lalu ganti file target"]
    L --> M["push riwayat SIMPAN dan laporkan hasil"]
    B -- "Muat" --> N["Buka file CSV"]
    N --> O{"File ada dan header sesuai"}
    O -- "Tidak" --> P["Laporkan error dan pertahankan data lama"]
    O -- "Ya" --> Q["Buat CandidateList sementara"]
    Q --> R["Baca dan parse baris berikutnya"]
    R --> S{"Baris valid dan status VALID"}
    S -- "Tidak" --> T["Laporkan nomor baris lalu batalkan seluruh load"]
    S -- "Ya" --> U["Tambahkan ke list sementara"]
    U --> V{"Masih ada baris"}
    V -- "Ya" --> R
    V -- "Tidak" --> W["Ganti list aktif dengan list sementara"]
    W --> X["push riwayat MUAT dan laporkan hasil"]
    T --> Y["Bersihkan list sementara dan pertahankan data lama"]
    E --> Z["Kembali ke menu"]
    H --> Z
    K --> Z
    M --> Z
    P --> Z
    X --> Z
    Y --> Z
```

## 10. Validasi dan status data

| Pemeriksaan | Aturan | Status/aksi |
|---|---|---|
| Field wajib kosong selain ID | `null`, `NA`, string kosong, atau "tidak diketahui" | `DATA_INCOMPLETE`, disimpan dengan field opsional kosong; tidak dihitung |
| Angka tidak dapat diparse | field terisi tetapi bukan angka sah | `INVALID`, record ditolak agar tidak menyimpan nilai palsu |
| Kontaminasi | 0 ≤ nilai ≤ 100 | di luar rentang → `INVALID`, record disimpan untuk diperbaiki |
| Potensi daur ulang | 0 ≤ nilai ≤ 100 | di luar rentang → `INVALID`, record disimpan untuk diperbaiki |
| Volume | > 0 dan finite | nol, negatif, NaN, atau infinite → `INVALID`, record disimpan untuk diperbaiki |
| Tingkat bahaya | bilangan bulat 0–4 | di luar itu → `INVALID`, record disimpan untuk diperbaiki |
| Kategori jenis sampah | salah satu whitelist | tak dikenal → `INVALID`, record disimpan untuk diperbaiki |
| Kategori karakteristik | salah satu whitelist | tak dikenal → `INVALID`, record disimpan untuk diperbaiki |
| ID | tidak kosong dan unik | kosong → `DATA_INCOMPLETE`, ditolak saat tambah/ubah; duplikat → `INVALID`, ditolak |
| Campuran kosong dan tidak sah | keduanya ada | `INVALID` dilaporkan dengan alasan lengkap |
| Normalisasi `max == min` | rentang nol | skor 50 untuk indikator itu |
| Pembulatan | tidak sebelum agregasi | simpan double; tampilkan 2 desimal |

Ringkasan kebijakan integritas:

- `DATA_INCOMPLETE` dan `INVALID` yang representable **boleh berada di linked list** agar dapat
  ditampilkan beserta alasannya.
- Keduanya **tidak** dihitung dan **tidak** masuk ranking; tidak ada skor 0 pengganti.
- Save hanya diizinkan bila **seluruh** record `VALID`; jika tidak, save dibatalkan dengan alasan.
- Load bersifat ketat dan transactional: semua baris harus berstatus `VALID`, jika tidak seluruh
  load dibatalkan dan data aktif lama dipertahankan.
- Dengan aturan ini, file hasil save selalu dapat dimuat kembali (round-trip) tanpa kehilangan
  status atau menyamarkan data kosong sebagai nol.

Whitelist kategori mengikuti `PROJECT_SPEC.md`:

- Jenis sampah: `ORGANIK`, `ANORGANIK_DAUR_ULANG`, `RESIDU`, `B3`.
- Karakteristik material: `MUDAH_TERURAI`, `DAPAT_DIDAUR_ULANG`, `RESIDU`, `BERBAHAYA`.

Kategori `B3`/`BERBAHAYA` hanya label simulasi. Aplikasi tidak menampilkan instruksi penanganan
limbah berbahaya.

## 11. Error handling

| Kondisi | Perilaku yang dirancang |
|---|---|
| Pilihan menu nonangka atau di luar rentang | Pesan kesalahan, menu diulang; tidak crash. |
| Input kosong | Pesan kesalahan, data tidak berubah. |
| EOF saat input/menu | Keluar aman setelah membersihkan list dan stack. |
| Record tidak ditemukan saat ubah/hapus/cari | Pesan "tidak ditemukan", data tidak berubah. |
| ID duplikat saat tambah/ubah | Tolak perubahan, tampilkan alasan. |
| List kosong | Pesan informatif; operasi traversal/ranking/search tidak crash. |
| Stack overflow | Tolak push, laporkan kapasitas penuh; data aplikasi tetap. |
| Stack underflow | Tolak pop/peek, laporkan riwayat kosong. |
| File tidak ditemukan/kosong/header salah | Laporkan; data aktif dipertahankan. |
| Baris CSV rusak/field kurang/duplikat | Laporkan nomor baris; batalkan seluruh load; data aktif dipertahankan. |
| File CSV memuat record non-`VALID` | Laporkan nomor baris dan alasan; batalkan seluruh load; data aktif dipertahankan. |
| Save saat list kosong atau ada record non-`VALID` | Batalkan save; tampilkan ID/alasan yang harus diperbaiki; file target lama tidak berubah. |
| Error tulis saat save | Hapus file sementara; file target lama dipertahankan; laporkan. |
| Pointer `nullptr` | Diperiksa sebelum dereference; tidak ada akses liar. |
| Alokasi node gagal | Laporkan kegagalan, jangan lanjutkan operasi parsial. |
| Pembersihan list | `clearList`/destructor menghapus setiap node satu kali. |

## 12. Aturan ranking

1. Hanya record `VALID` dan `scored` yang masuk array ranking.
2. Record `DATA_INCOMPLETE`/`INVALID` ditampilkan terpisah beserta alasannya dan tidak diberi peringkat.
3. Urutan: `S` menurun → `M1` menurun → `ID` menaik.
4. Perbandingan floating point memakai toleransi `1e-9` hanya untuk kesamaan; tidak membulatkan nilai.
5. Tampilan skor indikator, M1, M2, dan S memakai 2 desimal; nilai internal tetap presisi.
6. Ranking tidak mengubah urutan linked list sumber; array kerja berisi salinan record.
7. Data kosong/tidak diketahui tidak boleh diperlakukan sebagai skor 0.
8. Jika tidak ada record `VALID`, ranking kosong dengan pesan yang jelas.

## 13. Kompleksitas

| Operasi | Kompleksitas waktu | Kompleksitas ruang | Catatan |
|---|---|---|---|
| Traversal linked list | O(n) | O(1) tambahan | Mengunjungi setiap node satu kali. |
| Cari node by ID | O(n) | O(1) | Worst case di akhir/`nullptr`. |
| Insert di akhir (head-only) | O(n) | O(1) | O(1) bila menambah di kepala atau memelihara `tail`. |
| Update/delete by ID | O(n) | O(1) | O(n) untuk mencari; unlink O(1). |
| Count | O(1) bila `count` dipelihara; O(n) bila traversal | O(1) | Rancangan memelihara `count`. |
| Clear/destructor | O(n) | O(1) | Setiap node dihapus sekali. |
| Hitung min/max indikator | O(n) | O(1) | Satu lintasan per indikator. |
| Hitung M1/M2/S | O(n) | O(1) per record | Setelah min/max tersedia. |
| Selection Sort | O(n²) | O(1) tambahan di array kerja; O(n) untuk salinan | Perbandingan ± n(n-1)/2; swap ≤ n-1. |
| Ranking total | O(n²) | O(n) | Sort mendominasi. |
| Linear Search ID | O(n) worst, O(1) best | O(1) | Manual, bukan `std::find`. |
| Linear Search kategori | O(n) | O(k) untuk hasil | Semua kecocokan dikumpulkan. |
| Stack push/pop/peek | O(1) | O(1) per operasi; O(capacity) total | Array tetap + indeks `top`. |
| Save CSV | O(n) | O(1) tambahan | Menulis record VALID. |
| Load CSV | O(n²) worst bila cek duplikat naif per baris | O(n) | Dapat ditingkatkan dengan struktur bantu, tetap manual. |
| Call Stack runtime | O(d) kedalaman | O(d) frame | `d` = jumlah fungsi bersarang. |

Untuk n = 30, Selection Sort tetap memenuhi materi O(n²), sedangkan pencarian linear O(n) dan stack
O(1) per operasi. Tidak ada penggunaan `std::sort`, `std::find`, `std::list`, atau `std::stack`.

## 14. Konsistensi dengan spesifikasi

- Bobot M1 50/30/20 dan M2 40/35/25 tidak diubah.
- Formula `S = 0.50*M1 + 0.50*M2` tidak diubah.
- Tingkat bahaya memakai ordinal langsung 0/25/50/75/100 sesuai rubrik.
- Normalisasi kontaminasi COST, potensi daur ulang BENEFIT, volume URGENCY.
- `max == min` menghasilkan skor 50.
- Normalisasi dihitung dalam satu dataset dan satu skenario; bukan lintas kelompok.
- Hanya `VALID` yang dihitung dan diranking.
- Skor disimpan tanpa pembulatan; tampilan 2 desimal.
- Dataset utama 30 record `VALID`; fixture non-`VALID` dipisahkan dan tidak mencemari normalisasi.
- Save hanya diizinkan bila seluruh record `VALID`; record non-`VALID` tetap dapat berada di list
  untuk ditampilkan alasannya, tetapi save dibatalkan sampai data diperbaiki/dihapus.
- Load bersifat ketat: hanya file yang seluruh barisnya `VALID` yang menggantikan data aktif.
  File dengan record `DATA_INCOMPLETE`/`INVALID` ditolak secara transactional agar konsisten
  dengan save dan aman untuk round-trip.
- B3/berbahaya hanya label simulasi; tidak ada instruksi penanganan berbahaya.

## 15. Checklist verifikasi desain

- [x] IPO keseluruhan dan IPO M1/M2 tersedia.
- [x] Struktur `Candidate`, `Node`, linked list, dan stack ditetapkan.
- [x] Menu aplikasi dan handler dirancang.
- [x] Pseudocode validasi, M1, M2, normalisasi, sorting, searching, stack, save/load tersedia.
- [x] Flowchart Mermaid untuk alur utama, input/validasi, hitung skor, sorting/ranking, searching, dan penyimpanan tersedia.
- [x] Penggunaan pointer dan linked list dijelaskan.
- [x] Kompleksitas Selection Sort O(n²), Linear Search O(n), traversal O(n), dan stack O(1) dianalisis.
- [x] Aturan ranking dan tie-break ditetapkan.
- [x] Error handling dan validasi status ditetapkan.
- [x] Record non-`VALID` dapat ditampilkan alasannya; save/load ketat dan transactional.
- [x] Tidak ada source code aplikasi yang ditulis pada tahap 02.
