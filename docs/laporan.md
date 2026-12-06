# Laporan Proyek Akhir — Sistem Pencatat Nilai Kuis / Latihan Harian (CLI)

## 1. Ringkasan Proyek
Proyek ini merupakan implementasi dari rancangan pada [usulan-masalah.md](usulan-masalah.md) dan [rancangan.md](rancangan.md) berupa aplikasi terminal (CLI) berbahasa C untuk mencatat serta merekap nilai kuis harian kelas berkapasitas hingga 50 mahasiswa. Program dibangun menggunakan pustaka standar C (`stdio.h`, `string.h`, `ctype.h`) dan dipisah menjadi modul menu (`src/main.c`) serta modul fitur (`src/fitur.h` dan `src/fitur.c`).

## 2. Implementasi Fitur
Sesuai rancangan awal, fitur yang telah selesai dibangun meliputi:
1. **Tambah Data Nilai (`[1]`):** Membaca ID/NIM, nama, dan nilai (`0.0`–`100.0`) dengan validasi duplikasi ID, kekosongan teks, panjang karakter, serta rentang angka. Grade (`A`–`E`) dan status (`Lulus`/`Remedial` dengan KKM `75.0`) otomatis diisi melalui `isiStatusGrade`.
2. **Tampilkan Daftar & Rekap Nilai (`[2]`):** Menyajikan tabel daftar nilai sekaligus rekap kelas dalam satu layar melalui `tampilkanRingkasanNilai`, mencakup total mahasiswa, rata-rata nilai, nilai tertinggi & terendah beserta namanya, serta jumlah dan persentase kelulusan/remedial.
3. **Urutkan Nilai (`[3]`):** Mengurutkan data berdasarkan `nilai` menggunakan *Bubble Sort* (pilihan `1` Descending atau `2` Ascending) dan langsung memperbarui tampilan tabel beserta rekapnya.
4. **Cari Mahasiswa (`[4]`):** Mencari data mahasiswa berdasarkan ID/NIM menggunakan *Linear Search* (`cariIndexByID`) dan menampilkan detailnya.
5. **Navigasi Menu Berulang (`[0]`):** Menu berjalan terus dalam loop `do-while` sampai pengguna memilih `0` (Keluar). Input menu yang salah ditangani aman tanpa membuat program macet.

## 3. Struktur Repositori
```text
tugas-akhir-alprog-c-zauja/
├── README.md
├── .gitignore
├── data/
│   ├── .gitignore
│   └── contoh-data.txt
├── docs/
│   ├── usulan-masalah.md
│   ├── rancangan.md
│   ├── laporan.md
│   ├── pengujian.md
│   ├── catatan-proses.md
│   └── penggunaan-ai.md
└── src/
    ├── main.c
    ├── fitur.h
    └── fitur.c
```

## 4. Cara Kompilasi dan Menjalankan
Dari folder utama repositori, jalankan perintah kompilasi:
```bash
gcc -Wall -Wextra src/main.c src/fitur.c -o pencatat-nilai
```
Lalu jalankan program pada lingkungan Linux/macOS/WSL/Codespaces:
```bash
./pencatat-nilai
```
*(Jika menggunakan Windows yang membatasi eksekusi `.exe` lokal karena Device Guard/Application Control, program dapat dijalankan lewat GitHub Codespaces atau compiler online seperti OnlineGDB dengan mengunggah `fitur.h`, `fitur.c`, dan `main.c`.)*

## 5. Kesimpulan dan Saran Pengembangan
Seluruh fungsi yang direncanakan di awal proyek sudah berjalan terpisah dan modular tanpa duplikasi logika pencarian maupun tampilan rekap. Untuk pengembangan selanjutnya, program dapat ditambah fitur simpan/muat berkas (`.csv` atau `.txt`) agar data tetap tersimpan setelah aplikasi ditutup, serta fitur ubah atau hapus data mahasiswa.
