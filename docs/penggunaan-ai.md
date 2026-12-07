# Catatan Penggunaan AI

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah mempelajari sintaks serta fungsi pustaka C yang belum saya ketahui (seperti `#define`, `typedef struct`, `getchar`, `fgets`, `strlen`, `stdin`, `strcpy`), memvalidasi kesalahan pada kode program saya, serta mencari tahu cara memakai `gcc` dan cara menggunakan GitHub, bagian yang terpengaruh adalah cara penulisan input teks aman (`buangEnter` dan `bacaTeks`), bentuk `struct Siswa` di `src/main.c`, serta pengaturan `.gitignore` dan dokumentasi di `docs/`,kontribusi saya adalah merancang alur program pencatat nilai kuis harian, validasi nilai, perhitungan rekap, pengurutan, dan pencarian di `src/main.c`, menentukan batasan program, serta menguji dan memperbaiki bagian yang masih keliru, mengompilasinya dengan `gcc -Wall -Wextra -Werror src/main.c`, serta mencocokkan perintah `gcc` dan GitHub langsung saat saya jalankan.

## Ringkasan Percakapan Paling Berpengaruh

### 1. Mempelajari Sintaks dan Fungsi Library C yang Belum Diketahui
Pertanyaan yang diajukan: Bagaimana cara menyimpan banyak data mahasiswa yang punya nama, ID, dan nilai sekaligus di C, serta bagaimana cara membaca teks yang ada spasinya tanpa error?
Ringkasan jawaban AI: AI menjelaskan penggunaan `#define` untuk konstanta, `typedef struct` untuk menggabungkan beberapa tipe data menjadi satu tipe `Siswa`, serta fungsi standar di `stdio.h` dan `string.h` seperti `fgets` dengan `stdin` untuk membaca satu baris teks, `strlen` untuk menghitung panjang teks, `getchar` untuk membuang sisa tombol enter, serta `strcpy` untuk menyalin teks ke `grade` dan `status`.
Bagian yang dipakai, diubah, atau ditolak: Penjelasan dasar `#define`, `typedef struct`, `fgets`, `stdin`, `strlen`, `getchar`, dan `strcpy` saya pakai untuk menyusun `src/main.c`. Saran yang memakai fungsi atau penulisan yang terlalu rumit seperti pointer pada fungsi buatan sendiri dan fungsi string lanjutan saya tolak dan saya tulis ulang memakai `if-else` dan perulangan biasa.
Cara mengecek kebenarannya: Saya coba terapkan langsung di `src/main.c` lalu saya cek satu per satu apakah setiap barisnya masih bisa saya pahami sesuai materi looping.

### 2. Validasi Kesalahan Kode dan Input di Terminal
- **Pertanyaan yang diajukan:** Kenapa ketika saya salah mengetik huruf pada input menu atau nilai, program saya langsung berulang terus tanpa berhenti, dan bagaimana cara mengecek apakah kode `src/main.c` sudah bersih dari kesalahan?
- **Ringkasan jawaban AI:** AI menjelaskan bahwa `scanf` meninggalkan karakter huruf dan tombol enter di antrean input ketika gagal membaca angka, sehingga perulangan terus membaca sisa karakter yang sama. Solusinya adalah membersihkan sisa input dengan `while ((huruf = getchar()) != '\n' && huruf != EOF)` dan memakai `fgets` untuk membaca teks, lalu mengecek kebersihan kode dengan `gcc -Wall -Wextra -Werror`.
- **Bagian yang dipakai, diubah, atau ditolak:** Ide membuat fungsi `buangEnter` dan `bacaTeks` saya pakai di `src/main.c`, tetapi nama fungsi dan pesannya saya ubah memakai bahasa Indonesia yang sederhana agar mudah saya jelaskan.
- **Cara mengecek kebenarannya:** Saya periksa ulang kondisi `if-else` dan loop pada `tambahData`, `tampilkanData`, `urutkanData`, dan `cariData`, lalu memastikan hasil compile `gcc -Wall -Wextra -Werror src/main.c` tidak memunculkan warning atau error.

### 3. Cara Memakai `gcc` dan GitHub untuk Repositori Tugas
- **Pertanyaan yang diajukan:** Bagaimana perintah `gcc` untuk mengompilasi `src/main.c`, kenapa file `.exe` saya diblokir Windows, serta bagaimana cara memakai GitHub (`git add`, `git commit`, `git push`, dan `.gitignore`) secara bertahap?
- **Ringkasan jawaban AI:** AI memberikan contoh perintah `gcc -Wall -Wextra src/main.c -o pencatat-nilai`, menjelaskan bahwa blokir `.exe` berasal dari kebijakan keamanan Windows sehingga lebih aman dijalankan lewat OnlineGDB atau GitHub Codespaces, dan menjelaskan alur `git status`, `git add`, `git commit`, `git push origin main`, serta fungsi `.gitignore` agar file `.exe` dan folder tidak penting tidak ikut terunggah.
- **Bagian yang dipakai, diubah, atau ditolak:** Perintah `gcc` dan langkah dasar GitHub saya pakai untuk mengelola repositori saya secara bertahap, sedangkan file tidak penting seperti `.vscode/` dan `.exe` lokal saya hapus dan masukkan ke `.gitignore`.
- **Cara mengecek kebenarannya:** Saya cek langsung isi riwayat commit di repositori GitHub saya dan memastikan hanya file kode dan dokumentasi yang diperlukan yang masuk ke repositori.
