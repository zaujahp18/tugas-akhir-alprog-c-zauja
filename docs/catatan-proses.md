# Catatan Proses Pengerjaan

Catatan ini mendokumentasikan alur pengerjaan proyek dari tahap perumusan masalah dan rancangan, dilanjutkan ke implementasi kode secara bertahap, hingga tahap pengujian.

## Urutan Pengerjaan

### 1. Perencanaan Awal dan Penyusunan Dokumentasi Dasar (`docs/`)
Sebelum masuk ke penulisan kode, ruang lingkup masalah dirumuskan pada [usulan-masalah.md](usulan-masalah.md) dan arsitektur modul disiapkan pada [rancangan.md](rancangan.md). Pada tahap ini diputuskan beberapa penyederhanaan penting: Kode dipecah ke `src/main.c`, `src/fitur.h`, dan `src/fitur.c`.

### 2. Penyiapan Struktur Repositori
Folder awal repositori dibuat (`README.md`, `data/`, `docs/`, dan folder kode). Saat penyiapan awal sempat terjadi salah penamaan folder `scr/main.c` yang masih kosong, lalu dibenahi menjadi `src/main.c` bersamaan dengan penambahan `.gitignore` agar berkas hasil kompilasi (`*.exe`, `*.out`, `*.o`, `build/`) tidak ikut masuk ke Git.

### 3. Implementasi Kode Bertahap (`src/`)
Penulisan kode di `src/` dilakukan secara bertahap mengikuti rancangan:
- **Tahap 1 — Kerangka menu utama (`33d1299`):** Menyusun `src/main.c` berisi loop `do-while`, tampilan menu `[0]`–`[4]`, pembacaan input aman, dan placeholder tiap menu.
- **Tahap 2 — Struktur data, validasi input, dan Tambah Data (`61127a7`):** Memisahkan `src/fitur.h` dan `src/fitur.c`, menambahkan `struct Siswa`, konstanta `MAX_SISWA` & `KKM`, helper input (`bacaInt`, `bacaFloat`, `bacaTeks`), `cariIndexByID`, `isiStatusGrade`, dan `tambahData` untuk menu `[1]`.
- **Tahap 3 — Tampilan Daftar & Rekap Terpadu (`4c6b964`):** Mengimplementasikan `tampilkanRingkasanNilai` di `src/fitur.c` dan menyambungkannya ke menu `[2]` di `src/main.c`.
- **Tahap 4 — Pengurutan, Pencarian, dan Data Contoh (`d15b49a`):** Menambahkan `urutkanNilai` (*Bubble Sort*) dan `cariSiswa` (*Linear Search*), menghubungkan menu `[3]` dan `[4]` di `src/main.c`, serta membuat `data/contoh-data.txt`.

### 4. Pengujian dan Pelaporan
Setelah seluruh modul pada `src/` selesai disusun dan dikompilasi, hasil verifikasi dicatat di [pengujian.md](pengujian.md), ringkasan akhir dirapikan di [laporan.md](laporan.md), serta peran bantuan AI dicatat di [penggunaan-ai.md](penggunaan-ai.md).

## Kendala yang Ditemui dan Cara Mengatasinya
- **Salah nama folder (`scr` vs `src`):** Diperbaiki pada Tahap 1 dengan menghapus `scr/main.c` dan menempatkan seluruh berkas C di `src/`.
- **Masalah sisa input pada CLI:** Penggunaan `scanf` langsung sering menyebabkan loop tak berujung jika pengguna mengetik huruf saat program meminta angka. Masalah ini ditangani dengan membaca satu baris penuh memakai `fgets`, membersihkan sisa karakter jika melebihi buffer, lalu memvalidasi angka dengan `sscanf`.
- **Blokir file `.exe` di perangkat Windows (Device Guard):** Di laptop yang digunakan, kompilasi `gcc` berjalan normal dan menghasilkan binary tanpa error, tetapi sistem Windows memblokir eksekusi file `.exe` lokal karena kebijakan *Device Guard / Application Control*. Agar keamanan laptop tidak perlu diubah, uji jalan interaktif diarahkan ke lingkungan Linux/cloud seperti GitHub Codespaces atau OnlineGDB.
- **Kendala tombol `Enter` di terminal web browser:** Saat mencoba menjalankan di terminal web GitHub Codespaces, tombol `Enter` sempat terganggu oleh input browser/IME, yang bisa diatasi menggunakan `Ctrl + J` atau menjalankan lewat OnlineGDB.
