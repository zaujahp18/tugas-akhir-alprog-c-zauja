# Laporan Tugas Akhir - Pencatat Nilai Kuis / Latihan Harian

## 1. Analisis Masalah
Program ini ditujukan untuk dosen, asisten praktikum, atau tutor kelas dengan jumlah peserta sekitar 20 sampai 50 mahasiswa. Selama ini, nilai kuis atau latihan harian sering masih dicatat di kertas atau catatan terpisah, sehingga saat ingin merekap rata-rata kelas, mencari nilai tertinggi dan terendah, serta memisahkan peserta yang lulus dan remedial harus dihitung manual satu per satu.

Dari pengalaman saya saat mengikuti kelas dan obrolan singkat dengan penanggung jawab mata kuliah, bagian yang paling menyita waktu terjadi setelah kuis dikumpulkan. Pengajar kesulitan menyortir catatan dengan cepat untuk melihat siapa yang harus remedial, dan harus membuka catatan satu per satu ketika ada mahasiswa yang menanyakan nilainya berdasarkan NIM.

## 2. Solusi dan Batasan
Untuk membantu masalah tersebut, saya membuat program terminal (CLI) berbahasa C bernama **Pencatat Nilai Kuis / Latihan Harian** di berkas `src/main.c`. Program ini bisa mencatat data nilai mahasiswa, memberi grade dan status kelulusan otomatis, menampilkan tabel beserta rekap statistik dalam satu layar, mengurutkan nilai, dan mencari mahasiswa berdasarkan ID.

Supaya sesuai dengan materi yang sudah saya pelajari, program ini dibatasi sebagai berikut:
- Penyimpanan sementara di memori saja (belum menyimpan ke file permanen).
- Kapasitas maksimal `MAX_DATA = 50` mahasiswa.
- Nilai minimal lulus tetap `KKM = 75.0f`.
- Program selalu dimulai dari `0` data (data contoh disiapkan terpisah di `data/contoh-data.txt` untuk diinput manual).
- Tampilan hanya di terminal (CLI), tanpa tampilan jendela grafis.

## 3. Penjelasan Data yang Dipakai
Data mahasiswa disimpan dalam array `Siswa data[50]`. Setiap data bertipe `struct Siswa` yang berisi:
- `id[15]`: ID atau NIM mahasiswa (harus unik/tidak boleh kembar).
- `nama[50]`: nama mahasiswa.
- `nilai` (`float`): nilai kuis antara `0.0` sampai `100.0`.
- `grade[3]`: huruf nilai otomatis (`A` mulai 85, `B` mulai 75, `C` mulai 65, `D` mulai 50, `E` di bawah 50).
- `status[12]`: keterangan `Lulus` jika nilai >= `75.0` atau `Remedial` jika di bawah `75.0`.

Untuk kebutuhan demo dan pengujian manual, tersedia 5 data contoh di `data/contoh-data.txt` (`M001` sampai `M005`).

## 4. Pembagian Fungsi di `src/main.c`
Seluruh kode diletakkan di satu file `src/main.c` agar sederhana, dengan 8 fungsi di luar `main`:
1. `buangEnter`: membuang sisa ketikan atau tombol enter supaya tidak mengganggu input berikutnya.
2. `bacaTeks`: membaca teks memakai `fgets` dan membersihkan tanda enter di ujung teks.
3. `cariPosisiID`: mencari posisi indeks mahasiswa berdasarkan ID dari awal sampai akhir.
4. `isiGradeStatus`: menentukan huruf `grade` dan tulisan `status` berdasarkan `nilai`.
5. `tambahData`: memvalidasi kapasitas, ID unik, nama tidak kosong, dan rentang nilai `0` sampai `100`, lalu menambah data ke array.
6. `tampilkanData`: menampilkan pesan jika data kosong, atau mencetak tabel nilai dan rekap kelas (total peserta, rata-rata, nilai tertinggi dan terendah beserta namanya, serta jumlah dan persentase lulus maupun remedial).
7. `urutkanData`: mengurutkan nilai dari terbesar ke terkecil (pilihan `1`) atau terkecil ke terbesar (pilihan `2`), lalu memanggil `tampilkanData`.
8. `cariData`: meminta ketikan ID, memanggil `cariPosisiID`, lalu menampilkan rincian mahasiswa atau pesan tidak ditemukan.

## 5. Alasan Memilih Bubble Sort dan Sequential Search
- **Bubble Sort (untuk mengurutkan nilai):** Cara kerjanya sederhana karena hanya memakai perulangan `for` bersarang untuk membandingkan dua nilai yang bersebelahan dan menukarnya jika urutannya salah. Untuk jumlah data maksimal 50 mahasiswa, cara ini masih sangat cepat dan mudah saya pahami tanpa rumus yang rumit.
- **Sequential Search (untuk mencari ID):** Cara kerjanya mengecek data satu per satu secara berurutan dari indeks `0` sampai data terakhir memakai perulangan `for` dan `strcmp`. Selain mudah dibuat, cara ini bisa langsung dipakai meskipun data belum diurutkan terlebih dahulu.

## 6. Cara Compile dan Menjalankan Program
Untuk mengompilasi `src/main.c` dengan `gcc`, jalankan perintah berikut di folder utama proyek:

```bash
gcc -Wall -Wextra src/main.c -o pencatat-nilai
```

Lalu jalankan di terminal Linux, WSL, GitHub Codespaces, atau lewat OnlineGDB:

```bash
./pencatat-nilai
```

## 7. Kekurangan Program
1. Data akan hilang ketika program ditutup karena belum ada fitur simpan atau baca dari file.
2. Kapasitas maksimal hanya 50 mahasiswa dalam satu daftar kuis.
3. Belum ada fitur untuk mengubah atau menghapus data mahasiswa yang sudah terlanjur dimasukkan.
4. Nilai KKM masih tetap `75.0` di dalam kode dan belum bisa diganti langsung lewat menu.
