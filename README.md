# Pencatat Nilai Kuis / Latihan Harian berbasis (CLI)

 **Nama:** Zauja Ummu Aliyya. HP
 **Kelas:** MKB 1A
 **Mata Kuliah:** Algoritma dan Pemrograman

## 1. Ringkasan Masalah, Pengguna, Solusi, dan Batasan
**Calon Pengguna:** Dosen, asisten dosen, atau penanggung jawab mata kuliah.
**Masalah:** Pencatatan nilai kuis harian secara manual di kertas atau catatan terpisah menyulitkan rekap cepat, seperti menghitung rata-rata kelas, mencari nilai tertinggi dan terendah, memisahkan mahasiswa lulus dan remedial, serta mencari nilai lewat ID/NIM.
**Solusi:** Aplikasi terminal (CLI) berbahasa C pada src/main.c untuk mencatat nilai kuis (0.0-100.0), mengisi grade (A-E) dan status (Lulus/Remedial dengan KKM 75.0) otomatis, menampilkan tabel beserta rekap kelas dalam satu layar, mengurutkan nilai, dan mencari mahasiswa berdasarkan ID.
 **Batasan:** Data tersimpan sementara di memori selama program berjalan, kapasitas maksimal 50 mahasiswa, KKM tetap 75.0, program selalu mulai dari 0 data (tanpa muat data contoh otomatis di menu), dan berjalan di terminal saja tanpa GUI.

## 2. Daftar Fitur dan Pemetaan Konsep (src/main.c)
 Array of Struct dipakai di struct Siswa (src/main.c ) menyimpan id[15], nama[50], nilai, grade, dan lulus, dideklarasikan sebagai struct Siswa data[50] di main.
 Fungsi di luar main:
 buangEnter : membuang sisa ketikan atau tombol enter.
 cariPosisiID : mencari posisi data berdasarkan ID.
 hitungGrade : menentukan grade huruf (A-E) dari nilai.
 tambahData : menu [1] untuk menambah data dengan validasi kapasitas (50), ID unik, nama tidak kosong, dan rentang nilai 0-100, serta status lulus.
 tampilkanData : menu [2] untuk menampilkan tabel nilai dan rekap kelas (total, rata-rata, nilai tertinggi & terendah, jumlah & persentase lulus/remedial).
 urutkanData : menu [3] untuk mengurutkan nilai lalu memanggil tampilkanData.
 cariData : menu [4] untuk mencari data berdasarkan ID lalu menampilkan detail mahasiswa.
 Sorting: Menggunakan algoritma sorting, tepatnya Bubble Sort, pada fungsi urutkanData, yang mendukung pengurutan nilai dari terbesar ke terkecil (opsi 1) maupun terkecil ke terbesar (opsi 2).
 Searching: Menggunakan algoritma searching, yaitu Sequential Search, pada fungsi cariPosisiID, yang dimanfaatkan oleh cariData serta untuk mengecek ID duplikat pada tambahData.

## 3. Alur Program (Flowchart)
dibuat menggunakan flowchart.io (https://app.diagrams.net/#G1hwxhE1miLzXqnWTw-Xuh43KiPsmHxrrU#%7B%22pageId%22%3A%22HtYV9O8YKONk1CKok7mG%22%7D)

<img width="929" height="1372" alt="Flowchart drawio" src="https://github.com/user-attachments/assets/315b3932-4535-4c62-83fc-1460f9e067d5" />

## 4. Kompilasi, Cara Menjalankan, dan Contoh Penggunaan
 Compiler dan Lingkungan Pengujian: Dikompilasi dengan gcc (MinGW-W64 16.2.0). Pada perangkat Windows dengan pembatasan eksekusi .exe lokal (*Device Guard*), uji jalan interaktif dapat dilakukan lewat GitHub Codespaces, WSL, atau OnlineGDB.
 **Perintah Kompilasi:**
  ```bash
  gcc -Wall -Wextra -Werror src/main.c -o pencatat-nilai
  ```
 **Cara Menjalankan:**
  ```bash
  cd tugas-akhir-alprog-c-zauja
gcc -Wall -Wextra -Werror src/main.c -o pencatat-nilai
./pencatat-nilai
  ```
 **Contoh Penggunaan:**
  Pilih menu [1] lalu masukkan 5 data contoh dari [data/contoh-data.txt](data/contoh-data.txt) ("M001" 88.0, "M002" 68.5, "M003" 76.0, "M004" 92.5, "M005" 45.0). Setelah itu pilih [2] untuk menampilkan tabel dan rekap:
```text
  No  | ID         | Nama                 | Nilai | Grade | Status
  -----------------------------------------------------------------
  1   | M001       | Andi Pratama         |  88.0 | A     | Lulus
  2   | M002       | Budi Santoso         |  68.5 | C     | Remedial
  3   | M003       | Citra Lestari        |  76.0 | B     | Lulus
  4   | M004       | Dewi Anggraini       |  92.5 | A     | Lulus
  5   | M005       | Eka Saputra          |  45.0 | E     | Remedial
  -----------------------------------------------------------------
  REKAP NILAI KELAS:
  - Total Mahasiswa : 5
  - Rata-rata Nilai : 74.00
  - Nilai Tertinggi : 92.50 (Dewi Anggraini)
  - Nilai Terendah  : 45.00 (Eka Saputra)
  - Lulus (KKM 75)  : 3 orang (60.0%)
  - Remedial (< 75) : 2 orang (40.0%)
  
  ```

## 5. Tautan Berkas Dokumentasi dan Kode
1.Kode Program: [src/main.c](src/main.c)
2.Data Contoh Demo: [data/contoh-data.txt](data/contoh-data.txt)
3.Usulan Masalah: [docs/usulan-masalah.md](docs/usulan-masalah.md)
4.Rancangan Program: [docs/rancangan.md](docs/rancangan.md)
5.Laporan Akhir: [docs/laporan.md](docs/laporan.md)
6.Pengujian Program: [docs/pengujian.md](docs/pengujian.md)
7.Catatan Proses: [docs/catatan-proses.md](docs/catatan-proses.md)
8.Pernyataan Penggunaan AI: [docs/penggunaan-ai.md](docs/penggunaan-ai.md)

## 6. Video Presentasi
 Link Video Presentasi: (https://drive.google.com/drive/folders/1MN3IL0eSc0w96OPFT5pN_cn1ZxS3Buyb)

## 7. Keterbatasan Program dan Sumber Pustaka
 **Keterbatasan Program:**
  1. Data belum tersimpan ke file sehingga hilang saat program ditutup.
  2. Kapasitas maksimal hanya 50 mahasiswa dalam satu sesi kuis.
  3. Belum tersedia fitur ubah atau hapus data mahasiswa.
  4. Nilai KKM masih tetap 75.0 di dalam kode.
  **Sumber Pustaka dan Kode:**
   Pustaka standar bahasa C: <stdio.h> (printf, scanf, fgets, getchar) dan <string.h> (strlen, strcmp, strcpy), tanpa pustaka eksternal.
