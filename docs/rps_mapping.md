# Pemetaan Enam Materi RPS — K03

Dokumen ini memetakan enam materi wajib ke implementasi nyata, bukti source, bukti test, dan bukti
demo. Tidak ada materi yang hanya berupa nama/komentar.

| # | Materi RPS | File utama | Fungsi/struktur nyata | Bukti test | Bukti demo/UI | Bukti log |
|---:|---|---|---|---|---|---|
| 1 | **Sorting manual** | `src/algorithms.cpp`, `src/algorithms.hpp`, `src/ranking.cpp` | `selectionSortByPriority(CandidateList&)` menukar seluruh `Candidate` pada node; `priorityComesBefore` menerapkan tie-break `S` desc → `M1` desc → `ID` asc. | `tests/test_algorithms.cpp`: urutan terbalik, seri S/M1/ID, non-`VALID` di bawah. | Menu **6** menampilkan ranking terurut 30 record; web memakai Selection Sort JS dan menampilkan jumlah perbandingan/pertukaran. | `docs/logs/stage12_e2e_cli.log`, `docs/logs/stage12_final_test.log` |
| 2 | **Searching manual** | `src/algorithms.cpp`, `src/algorithms.hpp` | `linearSearchById` dan `linearSearchByJenis` melakukan traversal `Node*` dari `head`; mengembalikan match pertama atau `nullptr`. | `tests/test_algorithms.cpp`: ID ditemukan/tidak, jenis `ORGANIK` pertama, jenis tidak ada. | Menu **7** (ID) dan **8** (jenis); web menyediakan dua tombol pencarian. | `docs/logs/stage12_e2e_cli.log` |
| 3 | **Pointer** | `src/linked_list.hpp`, `src/linked_list.cpp`, `src/main.cpp` | `Node` memiliki `Node* next`; `CandidateList` menyimpan `head_`/`tail_`; traversal, pencarian, update, delete, dan swap memakai pointer. `printPointerMap` menampilkan alamat `head`, `Node*`, dan `next`. | `tests/test_linked_list.cpp` (84 pemeriksaan); ASan/UBSan bersih. | Menu **13** menampilkan peta pointer nyata (alamat hex). | `docs/logs/stage12_e2e_cli.log`, `docs/logs/stage12_final_asan.log` |
| 4 | **Linked List manual** | `src/linked_list.cpp`, `src/linked_list.hpp` | `CandidateList` singly linked list: `append`, `updateById`, `deleteById`, `findNodeById`, `clear`, move, swap, traversal; ID unik; tanpa `std::list`. | `tests/test_linked_list.cpp`: kosong, satu, banyak, duplikat, hapus head/tengah/tail, move/swap. | Menu **1/2/3/4/12**; web menampilkan tabel dan hapus record. | `docs/logs/stage12_final_test.log` |
| 5 | **Stack LIFO manual** | `src/activity_stack.hpp`, `src/activity_stack.cpp`, `src/main.cpp` | `ActivityStack` array tetap 100 entri: `push`, `pop`, `peek`, `fromTop`, `isEmpty`, `isFull`, overflow/underflow ditolak. Riwayat aktivitas TAMBAH/UBAH/HAPUS/MUAT/SIMPAN; undo mengambil TOP. | `tests/test_stack_csv.cpp` (83 pemeriksaan): LIFO, overflow ke-101, underflow, clear, undo. | Menu **9** riwayat (TOP terbaru), **14** undo. | `docs/logs/stage12_e2e_cli.log` |
| 6 | **Call Stack** | `src/ranking.cpp`, `src/main.cpp` | Pemanggilan bertingkat nyata: `showRanking → buildRanking → selectionSortByPriority`; trace `[CALL]`/`[RETURN]` dengan kedalaman. Bukan struktur `CallStack` palsu. | `tests/test_algorithms.cpp`: frame tercatat, urutan masuk/keluar bersarang, trace dapat dimatikan. | Menu **6** menampilkan trace runtime di atas hasil ranking. | `docs/logs/stage12_e2e_cli.log`, `docs/logs/stage05_ranking_trace.log` |

## Penjelasan keterkaitan

### 1. Sorting manual

Selection Sort dipilih karena mudah ditunjukkan secara visual pada linked list: cari kandidat
terbaik di sisa list, lalu tukar **seluruh isi `Candidate`** pada node terpilih. Tie-break
`S` desc → `M1` desc → `ID` asc membuat urutan deterministik meskipun Selection Sort tidak stabil.
Tidak ada `std::sort` pada `src/` dan `tests/`.

### 2. Searching manual

Linear Search menelusuri `Node* next` satu per satu. Pencarian ID mengembalikan node pertama dengan
ID sama; pencarian jenis mengembalikan record pertama dengan jenis tersebut. Tidak ada `std::find`.

### 3. Pointer

Pointer bukan sekadar deklarasi: `head_`, `tail_`, dan `next` dipakai untuk menyambung/memutus node,
traversal, serta menampilkan alamat memori. Menu 13 memperlihatkan `head`, alamat node, dan `next`
sehingga hubungan antar-node dapat diaudit.

### 4. Linked List manual

`CandidateList` mengelola memori node secara manual (alokasi pada append, `delete` pada
delete/clear/destruktor). Operasi move dan swap diuji agar tidak terjadi double free/dangling
pointer; ASan/UBSan bersih.

### 5. Stack LIFO manual

`ActivityStack` menyimpan riwayat aktivitas pada array tetap berkapasitas 100. Push ke-101 ditolak
(overflow) tanpa merusak data teratas; pop/peek pada stack kosong ditolak (underflow). Undo
mengambil entri TOP sehingga aksi terbaru dibatalkan lebih dulu.

### 6. Call Stack

Call Stack terlihat dari pemanggilan fungsi nyata saat ranking. `showRanking` memanggil
`buildRanking`, yang memanggil `selectionSortByPriority`. Trace `[CALL]`/`[RETURN]` menunjukkan
urutan masuk/keluar yang bersarang. Ini berbeda dari `ActivityStack` yang merupakan Stack LIFO
aplikasi.

## Perintah verifikasi cepat

```bash
# Enam materi pada source
rg -n 'selectionSortByPriority|linearSearchById|linearSearchByJenis|Node\*|ActivityStack|showRanking|buildRanking' src

# Tidak ada algoritma STL pengganti pada aplikasi/test
rg -n 'std::sort|std::find|std::list|std::stack' src tests    # harus 0 baris

# Bukti test
make clean && make test        # 340 PASS
make test-asan                 # 340 PASS, tanpa laporan sanitizer

# Bukti demo
./app                          # menu 6 (sorting/Call Stack), 7/8 (search), 9/14 (stack), 13 (pointer)
```

## Catatan kejujuran

- `tools/validate_dataset.cpp` memakai `std::sort` **hanya** untuk median/statistik dan simulasi
  sensitivitas WHAT-IF di tahap 11. Itu bukan pengganti algoritma wajib aplikasi dan tidak dipakai
  oleh `src/`/`tests/`. Detail: `docs/final_audit.md`.
- Demo web memakai Selection Sort/Linear Search JavaScript untuk parity; implementasi algoritma
  utama yang dinilai tetap C++17.
- Trace Call Stack hanya ditampilkan saat diminta (menu 6) dan dapat dimatikan; tidak mengubah
  hasil ranking.
