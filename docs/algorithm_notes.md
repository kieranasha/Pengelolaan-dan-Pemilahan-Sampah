# Catatan Algoritma Tahap 05 — K03

Dokumen ini mencatat implementasi **Selection Sort manual**, **Linear Search manual**, tie-break,
Call Stack runtime, pseudocode, trace, kompleksitas, lokasi kode, dan bukti pengujian tahap 05.
Tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` yang dipakai untuk menggantikan
algoritma manual.

## 1. Konteks dan batas tahap

- Sorting memakai field `skorAkhir`, `m1`, dan `id` pada `Candidate`.
- Perhitungan nilai M1/M2 belum diimplementasikan pada tahap 05; field skor masih nol pada aplikasi
  sampai tahap 06–07 mengisinya. Pengujian tahap 05 mengisi skor sintetis untuk memverifikasi
  algoritma dan tie-break secara terpisah.
- Ranking hanya menampilkan record berstatus `VALID`. Record `DATA_INCOMPLETE`/`INVALID` boleh berada
  di linked list, tetapi ditempatkan di bawah record `VALID` dan tidak ditampilkan sebagai ranking.
- Selection Sort menukar **seluruh isi record** (`Candidate`), bukan hanya pointer atau satu field.

## 2. Aturan tie-break

Urutan prioritas record:

1. `status == VALID` sebelum status lain.
2. `skorAkhir` lebih besar lebih dahulu (menurun).
3. Jika `skorAkhir` sama, `m1` lebih besar lebih dahulu (menurun).
4. Jika `m1` juga sama, `id` lebih kecil lebih dahulu (menaik).

Aturan ini sesuai prompt tahap 05 dan tidak membulatkan skor sebelum perbandingan.

## 3. Selection Sort manual

### Pseudocode

```text
selectionSortByPriority(list):
    selected = list.head
    while selected != null:
        best = selected
        candidate = selected.next
        while candidate != null:
            if priorityComesBefore(candidate.data, best.data):
                best = candidate
            candidate = candidate.next
        if best != selected:
            temporary = selected.data
            selected.data = best.data
            best.data = temporary
        selected = selected.next
```

### Trace contoh urutan terbalik

Input: `A(S=10)`, `B(S=20)`, `C(S=30)`.

| Putaran | `selected` | Kandidat dibandingkan | `best` | Aksi | Urutan setelah putaran |
|---:|---|---|---|---|---|
| 1 | A | B, C | B | tukar A dan B | B, A, C |
| 2 | A | C | C | tukar A dan C | B, C, A |
| 3 | C | tidak ada | C | tidak tukar | B, C, A |

Hasil: `B(S=30)`, `C(S=20)`, `A(S=10)`.

### Trace contoh skor seri

Input: `A(S=80,M1=60)`, `B(S=80,M1=70)`, `C(S=80,M1=70)`, `D(S=90,M1=0)`.

Hasil: `D`, `B`, `C`, `A`.

- `D` paling depan karena `S=90`.
- `B` dan `C` memiliki `S` dan `M1` sama; `B` mendahului `C` karena ID menaik.
- `A` berada setelah `B`/`C` karena `M1=60` lebih rendah.

## 4. Linear Search manual

### Pseudocode ID

```text
linearSearchById(list, id):
    current = list.head
    while current != null:
        if current.data.id == id:
            return current
        current = current.next
    return null
```

### Pseudocode atribut domain

```text
linearSearchByJenis(list, jenis):
    current = list.head
    while current != null:
        if current.data.jenisSampah == jenis:
            return current
        current = current.next
    return null
```

Pencarian mengembalikan **match pertama** pada urutan linked list saat itu. Perbandingan ID dan
`jenis_sampah` bersifat exact/case-sensitive. Target tidak ditemukan mengembalikan `nullptr`.

## 5. Call Stack runtime

Alur fungsi nyata pada menu ranking:

```text
main
  -> mainMenu
       -> showRankingMenu
            -> showRanking
                 -> buildRanking
                      -> selectionSortByPriority
                           -> priorityComesBefore (dipanggil berulang)
```

`showRanking`, `buildRanking`, dan `selectionSortByPriority` menulis jejak masuk/keluar saat
`trace=true`. Ini adalah pemanggilan fungsi bertingkat nyata, bukan struktur `CallStack` buatan.

Trace aktual dari `docs/logs/stage05_ranking_trace.log`:

```text
[CALL] showRanking
[CALL]   buildRanking
[CALL]     selectionSortByPriority
[RETURN]     selectionSortByPriority
[RETURN]   buildRanking
Ranking berdasarkan skor saat ini (30 record VALID):
...
[RETURN] showRanking
```

Urutan `[CALL]` dan `[RETURN]` bersarang sesuai mekanisme call stack mesin. Pengujian juga memeriksa
urutan tersebut secara eksplisit.

## 6. Kompleksitas

| Operasi | Waktu | Ruang tambahan | Catatan |
|---|---|---|---|
| Selection Sort | O(n²) | O(1) pointer + satu `Candidate` sementara | Perbandingan `n(n-1)/2`; swap record paling banyak `n-1`. |
| Linear Search ID | O(n) | O(1) | Best case O(1), worst case O(n). |
| Linear Search jenis | O(n) | O(1) | Mengembalikan match pertama. |
| `buildRanking` | O(n²) | O(1) | Hitung VALID O(n), lalu Selection Sort O(n²). |
| `showRanking` | O(n²) | O(1) | Sorting O(n²) + traversal tampilan O(n). |

Penyalinan `Candidate` saat swap mencakup string dan field lain; karena jumlah record tepat 30,
biaya praktis kecil. Kompleksitas algoritma tetap O(n²) untuk perbandingan.

## 7. Lokasi kode

| Bagian | Lokasi |
|---|---|
| Komparator tie-break | `src/algorithms.cpp:27` — `priorityComesBefore` |
| Selection Sort manual | `src/algorithms.cpp:42` — `selectionSortByPriority` |
| Linear Search ID | `src/algorithms.cpp:63` — `linearSearchById` |
| Linear Search jenis | `src/algorithms.cpp:86` — `linearSearchByJenis` |
| Alur ranking | `src/ranking.cpp:49` — `buildRanking`; `src/ranking.cpp:58` — `showRanking` |
| Menu pencarian/ranking | `src/main.cpp:210`, `src/main.cpp:223`, `src/main.cpp:254`, `src/main.cpp:277` |
| Pengujian algoritma | `tests/test_algorithms.cpp:59`, `:77`, `:89`, `:108`, `:127`, `:142`, `:171`, `:211` |
| Log pengujian | `docs/logs/stage05_tests.log` |
| Log trace aplikasi | `docs/logs/stage05_ranking_trace.log` |

## 8. Bukti pengujian

Kasus yang diuji:

- List kosong: sort aman, pencarian mengembalikan `nullptr`, ranking kosong, trace tetap berjalan.
- Satu elemen: urutan dan skor tidak berubah.
- Urutan terbalik: `A(10)`, `B(20)`, `C(30)` menjadi `B`, `C`, `A`; seluruh record ikut tertukar.
- Skor seri: `S` menurun, lalu `M1` menurun, lalu `ID` menaik.
- Record non-`VALID`: tetap di bawah record `VALID`.
- Linear Search ID: target ditemukan dan tidak ditemukan, termasuk overload `const`.
- Linear Search jenis: match pertama dan target tidak ditemukan.
- Call Stack: urutan frame masuk/keluar bersarang; trace dapat dimatikan.
- `buildRanking`: hanya menghitung `VALID`; record invalid tetap di bawah.

Hasil aktual:

- `make test`: 84 pemeriksaan linked list/loader + 25 pemeriksaan algoritma = **109 pemeriksaan,
  0 gagal**.
- `make test-asan`: hasil yang sama dengan `-fsanitize=address,undefined`, **0 laporan sanitizer**.
- Demo aplikasi: ranking 30 record `VALID`, trace `showRanking -> buildRanking ->
  selectionSortByPriority`, lalu pencarian jenis `ORGANIK` dan ID `K03-002` berhasil.

## 9. Keterbatasan tahap 05

- Pada tahap 05 skor M1/M2 belum dihitung. Tahap 06 mengisi M1; M2 dan `S` masih nol sampai tahap 07, sehingga ranking setelah menu 11 terurut melalui tie-break M1.
- Integrasi ranking final, filter/ranking tampilan, dan menu lengkap telah dikerjakan pada tahap 08;
  lihat `docs/final_scoring.md`.
- Selection Sort tidak dijamin stabil, tetapi tie-break `S`, `M1`, dan `ID` membuat urutan deterministik.
- Record non-`VALID` tidak masuk ranking; kebijakan save/load final tetap menunggu tahap 09.
