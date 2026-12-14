# AGENTS.md — Aturan kerja OpenCode untuk proyek K03

Dokumen ini mengikat semua tahap Praktik 01–12. Baca bersama `00_README.md`, prompt tahap yang
sedang dikerjakan, dan `PROJECT_SPEC.md`.

## 1. Urutan kerja
- Kerjakan **satu prompt per tahap** sesuai urutan `01_` sampai `12_`.
- Baca `00_README.md`, prompt tahap aktif, `PROJECT_SPEC.md`, `PROGRESS.md`, dan file relevan
  sebelum mengubah apa pun.
- Jangan mengerjakan tahap berikutnya sebelum tahap aktif selesai, diperiksa, dan dilaporkan.
- Jangan menimpa pekerjaan yang sudah ada tanpa membacanya lebih dulu.
- Ubah hanya file yang diperlukan untuk tahap aktif.

## 2. Batas AI, biaya, dan online
- Gunakan **hanya OpenCode dengan model Big Pickle**. Dilarang memakai/mengonfigurasi provider atau
  model AI lain, fallback, atau auto-switch.
- Kerjakan secara online di GitHub Codespaces dalam **kuota gratis**. Dilarang billing, upgrade,
  kartu kredit, API key berbayar, hosting/database/domain berbayar, atau langganan.
- **FULL STOP** jika Big Pickle mencapai limit/kuota/rate limit, tidak tersedia, meminta bayar/upgrade,
  atau status gratis tidak pasti. Jangan retry berulang dan jangan pindah model.
- **FULL STOP** jika kuota Codespaces/Pages gratis habis atau berisiko biaya.
- Saat FULL STOP: simpan pekerjaan lokal, catat tahap terakhir dan alasan di `PROGRESS.md`, lalu
  laporkan; lanjutkan hanya setelah pengguna meminta eksplisit dan akses gratis tersedia kembali.

## 3. Implementasi
- Implementasi utama **C++17** dengan `g++` dan standard library.
- Python tidak boleh menjadi implementasi, generator, atau validator utama.
- Dataset **tepat 30 record sintetis**, seluruhnya fiktif, seed default **42**, dapat direproduksi.
- Terapkan enam materi secara bermakna: Sorting manual, Searching manual, Pointer, Linked List manual,
  Stack LIFO manual, dan Call Stack melalui pemanggilan fungsi bertingkat nyata.
- Dilarang mengganti algoritma manual dengan `std::sort`, `std::find`, `std::list`, atau `std::stack`.
- Simpan presisi internal; tampilkan skor 2 desimal; jangan membulatkan sebelum agregasi.
- Jangan mengubah bobot, formula, atau rubrik dari `PROJECT_SPEC.md`.

## 4. Integritas data
- Status record: `VALID`, `DATA_INCOMPLETE`, `INVALID`.
- Data kosong/tidak diketahui = `DATA_INCOMPLETE`, **bukan** skor 0.
- Nilai di luar rentang/kategori tak dikenal/duplikat = `INVALID`.
- Hanya `VALID` yang dihitung dan masuk ranking.
- Terapkan aturan normalisasi BENEFIT/COST/URGENCY, ordinal, kategori, dan `max == min` (skor 50).
- Kategori B3/berbahaya hanya label simulasi; jangan memberi instruksi penanganan berbahaya.

## 5. Bukti dan kejujuran
- Jangan mengklaim build/test berhasil tanpa benar-benar menjalankannya.
- Catat hasil sebagai `PASS`, `FAIL`, atau `NOT RUN` disertai perintah dan log ringkas.
- Jangan mencetak seluruh dataset atau seluruh source code ke percakapan.
- Laporkan file yang dibuat/diubah, perintah yang dijalankan, hasil aktual, dan masalah tersisa.
- Perbarui `PROGRESS.md` berdasarkan bukti aktual setiap selesai tahap.

## 6. Keamanan dan privasi
- Jangan menaruh token, password, API key, secret, atau kredensial di source, config, README, commit,
  atau repository.
- Hapus data pribadi/identitas nyata; dataset harus sintetis.
- Jangan mengubah visibility, permission, billing, atau pengaturan organisasi tanpa kewenangan.

## 7. Publikasi dan Git
- Jangan `git push`, mengubah visibility, atau mengaktifkan GitHub Pages tanpa persetujuan eksplisit
  bahwa repository boleh publik dan hasil boleh dipublikasikan.
- `git add`/`commit`/`push` hanya setelah pengguna menyetujui publikasi dan memastikan tidak ada secret.
- Jika publikasi terhalang izin/kebijakan, catat `PUBLISH_BLOCKED` di `PROGRESS.md` dan laporkan.
- Jangan mengarang URL demo. `WEB_DEMO_URL.txt` hanya menyatakan URL yang sudah diuji tanpa login.
- Jika autentikasi gagal atau GitHub meminta pembayaran/upgrade, FULL STOP.

## 8. Gaya kerja
- Utamakan perubahan kecil, terfokus, dan mudah diuji.
- Ikuti konvensi file dan kode yang sudah ada.
- Jangan menambahkan komentar kode kecuali diminta atau diperlukan untuk kejelasan algoritma wajib.
- Dokumentasi berbahasa Indonesia yang jelas dan konsisten.
- Akhiri setiap tahap dengan ringkasan singkat dan status bukti, bukan klaim tanpa dasar.
