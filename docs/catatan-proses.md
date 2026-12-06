# Catatan Proses Pengerjaan

## 1. Tahap 1 - Usulan Masalah (2 - 3 Desember 2026)
- **Apa yang dikerjakan:** Menentukan topik program pencatat nilai kuis harian, siapa penggunanya, masalah penghitungan manual di kelas, serta membatasi fitur agar tetap realistis (kapasitas 50 mahasiswa, KKM tetap `75.0`, mulai dari `0` data, tanpa database atau GUI).
- **Kendala dan keputusan:** Awalnya sempat ada ide fitur muat data contoh otomatis di menu dan tampilan yang terpisah-pisah. Supaya program lebih ringkas dan mulai dari `0` data sesuai kenyataan di kelas, fitur muat data contoh otomatis ditiadakan dan dipindah ke daftar data contoh terpisah di `data/contoh-data.txt`.
- **Perubahan yang dilakukan:** Membuat struktur folder awal di repositori (`README.md`, `data/`, `docs/`) dan merapikan nama folder kode yang sempat salah ketik `scr` menjadi `src`.

## 2. Tahap 2 - Rancangan dan Progres Kode (3 - 6 Desember 2026)
- **Apa yang dikerjakan:** Merancang `struct Siswa`, alur menu `0` sampai `4` (termasuk gambar alur awal di `docs/flowchart-main.png`), lalu menulis kode secara bertahap mulai dari kerangka menu, fitur tambah data, tampilan tabel dan rekap kelas, hingga pengurutan dan pencarian ID.
- **Kendala dan keputusan:**
  1. Saat mengetik huruf pada input angka di C, `scanf` sempat membuat program masuk ke perulangan terus-menerus. Diatasi dengan menambahkan `buangEnter` dan fungsi `bacaTeks` memakai `fgets`.
  2. Awalnya kode sempat dipisah ke `fitur.h` dan `fitur.c` serta memakai pointer (`*` dan `->`). Karena materi kuliah yang baru saya pelajari masih sampai looping dan supaya lebih mudah dipahami pemula, akhirnya seluruh kode disatukan ke satu file `src/main.c` dengan istilah sederhana dan tanpa pointer pada fungsi buatan sendiri.
- **Perubahan yang dilakukan:** Menghapus `src/fitur.h` dan `src/fitur.c`, menggabungkan dan menyederhanakan semua fungsi ke `src/main.c`, serta membersihkan berkas yang tidak diperlukan seperti `.exe` lokal, `.vscode/`, dan `data/.gitignore` kosong.

## 3. Tahap 3 - Hasil Akhir dan Pengujian (6 Desember 2026)
- **Apa yang dikerjakan:** Mengecek kompilasi kode akhir `src/main.c`, menyiapkan 6 skenario uji di `docs/pengujian.md`, dan merapikan seluruh dokumen di folder `docs/`.
- **Kendala dan keputusan:** Saat mencoba menjalankan program di laptop Windows lewat PowerShell maupun CMD, file `.exe` diblokir oleh kebijakan *Device Guard / Application Control* perangkat. Saat dicoba di terminal web GitHub Codespaces, tombol `Enter` browser sempat terganggu IME/ekstensi. Diputuskan untuk tidak mengubah keamanan laptop dan mengarahkan uji jalan interaktif ke OnlineGDB atau GitHub Codespaces (dengan `Ctrl + J` bila `Enter` terhambat).
- **Perubahan yang dilakukan:** Memastikan `gcc -Wall -Wextra -Werror src/main.c` lulus tanpa error dan melengkapi isi `docs/usulan-masalah.md`, `docs/rancangan.md`, `docs/laporan.md`, `docs/pengujian.md`, `docs/catatan-proses.md`, dan `docs/penggunaan-ai.md`.
