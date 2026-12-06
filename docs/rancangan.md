# Rancangan Program

## 1. Langkah Kerja Program (Pseudocode Sederhana)
Alur awal program juga sudah saya gambarkan pada berkas `docs/flowchart-main.png`. Secara sederhana, langkah kerja program di `src/main.c` adalah sebagai berikut:

```text
Mulai
Siapkan array data[50] dan jumlah = 0
Ulangi selama pilihan != 0:
    Tampilkan jumlah data tersimpan (jumlah / 50) dan menu 0 sampai 4
    Baca angka pilihan dari pengguna
    Jika input bukan angka:
        Tampilkan pesan input salah, buang sisa ketikan, ulangi menu
    Jika pilihan == 1: jalankan tambahData
    Jika pilihan == 2: jalankan tampilkanData
    Jika pilihan == 3:
        Jika jumlah == 0: tampilkan pesan belum ada data
        Selain itu: minta pilih urutan (1 atau 2), lalu jalankan urutkanData
    Jika pilihan == 4: jalankan cariData
    Jika pilihan == 0: tampilkan pesan selesai dan keluar dari perulangan
    Selain angka 0 sampai 4: tampilkan pesan menu tidak ada
Selesai
```

## 2. Bentuk Struct Data
Di dalam `src/main.c`, saya memakai `MAX_DATA = 50`, `KKM = 75.0f`, dan `struct Siswa`:

```c
typedef struct {
    char id[15];
    char nama[50];
    float nilai;
    char grade[3];
    char status[12];
} Siswa;
```

Alasan saya memilih isi struct seperti itu:
- `id[15]`: untuk menyimpan NIM/ID mahasiswa yang berupa gabungan huruf dan angka.
- `nama[50]`: cukup panjang untuk menampung nama lengkap mahasiswa beserta spasi.
- `nilai`: memakai `float` supaya bisa menampung nilai desimal seperti `68.5` atau `92.5`.
- `grade[3]`: untuk menyimpan huruf nilai (`A`, `B`, `C`, `D`, atau `E`).
- `status[12]`: untuk menyimpan tulisan `Lulus` atau `Remedial`.

## 3. Daftar Fungsi di `src/main.c`
Semua kode saya taruh di satu file `src/main.c` dengan pembagian fungsi di luar `main`:
1. `buangEnter`: membuang sisa ketikan atau tombol enter di belakang input supaya input berikutnya tidak langsung terlewat.
2. `bacaTeks`: membaca teks dari keyboard memakai `fgets` dan menghapus tanda enter di akhir kata.
3. `cariPosisiID`: mengecek posisi data berdasarkan `id` dari indeks pertama sampai terakhir (*Linear Search*). Dipakai oleh `tambahData` (cek ID kembar) dan `cariData`.
4. `isiGradeStatus`: mengisi huruf grade (`A` mulai 85, `B` mulai 75, `C` mulai 65, `D` mulai 50, `E` di bawah 50) dan status (`Lulus` jika nilai >= 75.0, `Remedial` jika di bawah 75.0).
5. `tambahData`: mengecek apakah data sudah penuh (50), mengecek ID tidak kosong dan tidak kembar, mengecek nama tidak kosong, mengecek nilai antara 0 sampai 100, lalu menyimpan data baru.
6. `tampilkanData`: memberi tahu jika data masih kosong, atau mencetak tabel daftar nilai sekaligus rekap kelas (jumlah mahasiswa, rata-rata, nilai tertinggi & terendah beserta namanya, serta jumlah dan persentase yang lulus dan remedial).
7. `urutkanData`: mengurutkan data berdasarkan nilai memakai *Bubble Sort* (pilihan `1` dari nilai terbesar ke terkecil, pilihan `2` dari terkecil ke terbesar), lalu langsung memanggil `tampilkanData`.
8. `cariData`: meminta ID/NIM dari pengguna, memanggil `cariPosisiID`, lalu menampilkan rincian data jika ketemu atau pesan tidak ditemukan jika tidak ada.

## 4. Tampilan Menu di Terminal

```text
=============================================
   PENCATAT NILAI KUIS / LATIHAN HARIAN
=============================================
Data tersimpan: 0 / 50 | KKM: 75.0
---------------------------------------------
[1] Tambah Data Nilai
[2] Tampilkan Daftar dan Rekap Nilai
[3] Urutkan Nilai
[4] Cari Mahasiswa
[0] Keluar
---------------------------------------------
Pilih menu [0-4]:
```

## 5. Kesulitan yang Dialami dan Cara Mengatasinya
Kesulitan pertama yang saya alami sebagai pemula adalah saat mengetik huruf di bagian angka atau saat menekan tombol enter sesudah `scanf`, menu di terminal jadi melompat atau berulang terus tanpa berhenti. Masalah ini saya atasi dengan membuat fungsi `buangEnter` untuk membuang sisa ketikan dan memakai `bacaTeks` dengan `fgets` untuk input teks.

Kesulitan kedua adalah soal pemisahan file. Awalnya saya sempat mencoba memisah kode ke file `fitur.h` dan `fitur.c` serta memakai pointer (`*` dan `->`), tetapi bagi saya yang baru belajar sampai materi looping, cara itu terasa terlalu rumit. Akhirnya seluruh kode saya satukan di `src/main.c` dan fungsinya dibuat mengembalikan nilai biasa tanpa pointer supaya lebih mudah saya baca dan jelaskan.
