# Rancangan Sistem

Dokumen ini menjadi acuan sebelum penulisan kode di folder `src/` dimulai.

## Rencana Struktur Berkas
Agar alur tampilan menu tidak menumpuk bersama logika pengolahan data, kode program direncanakan terpisah ke dalam tiga berkas di folder `src/`:
- `src/main.c` — Titik masuk program (`main`), deklarasi array data siswa, serta loop menu utama.
- `src/fitur.h` — Konstanta batas kapasitas dan KKM, definisi `struct Siswa`, serta prototipe fungsi.
- `src/fitur.c` — Implementasi fungsi validasi input dan seluruh logika fitur.

Untuk keperluan uji coba dan demo manual, nantinya juga disiapkan berkas `data/contoh-data.txt` yang berisi 5 data simulasi.

## Rancangan Struktur Data
Data mahasiswa akan disimpan menggunakan `array of struct` dengan rancangan struktur sebagai berikut:

```c
#define MAX_SISWA 50
#define KKM 75.0f

typedef struct {
    char id[15];
    char nama[50];
    float nilai;
    char grade[3];
    char status[12];
} Siswa;
```

## Pembagian Fungsi yang Direncanakan
1. **Helper pembacaan input (`bacaInt`, `bacaFloat`, `bacaTeks`)**
   Input akan dibaca per baris memakai `fgets` (bukan `scanf` langsung) lalu dicek dengan `sscanf` atau pengecekan panjang karakter. Tujuannya supaya program tidak mengalami *infinite loop* saat pengguna salah mengetik huruf pada input angka.
2. **`cariIndexByID(const Siswa data[], int n, const char *id)`**
   Menggunakan algoritma *Linear Search* untuk mencari posisi data berdasarkan `id`. Fungsi ini dirancang agar bisa dipakai ulang di dua fitur sekaligus: mengecek ID duplikat saat tambah data dan mencari data mahasiswa.
3. **`isiStatusGrade(Siswa *s)`**
   Mengisi kolom `grade` dan `status` secara otomatis dari `nilai`:
   - `A` (`>= 85`), `B` (`>= 75`), `C` (`>= 65`), `D` (`>= 50`), `E` (`< 50`)
   - `Lulus` (`>= 75.0`), `Remedial` (`< 75.0`)
4. **`tambahData(Siswa data[], int *n)`**
   Mengecek kapasitas array (`*n >= MAX_SISWA`), memastikan ID belum terdaftar melalui `cariIndexByID`, memvalidasi nama tidak kosong, memvalidasi nilai di rentang `0.0`–`100.0`, lalu mengisi grade/status otomatis.
5. **`tampilkanRingkasanNilai(const Siswa data[], int n)`**
   Jika `n == 0`, program menampilkan informasi bahwa data masih kosong. Jika sudah ada data, fungsi mencetak tabel daftar nilai (`No`, `ID`, `Nama`, `Nilai`, `Grade`, `Status`) diikuti langsung oleh rekap kelas (total, rata-rata, nilai tertinggi & terendah, serta jumlah/persentase Lulus dan Remedial).
6. **`urutkanNilai(Siswa data[], int n, int descending)`**
   Mengurutkan array berdasarkan `nilai` menggunakan algoritma *Bubble Sort* sesuai arah yang dipilih (`1` = Descending, `2` = Ascending), lalu langsung memanggil `tampilkanRingkasanNilai`.
7. **`cariSiswa(const Siswa data[], int n)`**
   Meminta input ID/NIM, mencarinya lewat `cariIndexByID`, lalu menampilkan detail mahasiswa jika ditemukan atau pesan pemberitahuan jika tidak ditemukan.

## Rancangan Alur Program dan Antarmuka Menu
Program dimulai dari kondisi kosong (`n = 0`) dan menjalankan loop `do-while` hingga pengguna memilih `0`:

```text
=============================================
   PENCATAT NILAI KUIS / LATIHAN HARIAN
=============================================
Data tersimpan: 0 / 50 | KKM: 75.0
---------------------------------------------
[1] Tambah Data Nilai
[2] Tampilkan Daftar & Rekap Nilai
[3] Urutkan Nilai (Peringkat / Remedial)
[4] Cari Mahasiswa (berdasarkan ID)
[0] Keluar
---------------------------------------------
Pilih menu [0-4]: _
```

Alur eksekusi per pilihan:
- Pilihan `1` menjalankan proses tambah data.
- Pilihan `2` langsung menampilkan tabel daftar nilai beserta rekap kelas dalam satu layar.
- Pilihan `3` meminta pilihan urutan (`1` tertinggi ke terendah atau `2` terendah ke tertinggi), mengurutkan data, lalu menampilkan hasil tabel dan rekapnya.
- Pilihan `4` meminta ID/NIM dan menampilkan detail mahasiswa yang cocok.
- Pilihan `0` mengakhiri loop dan menutup program, sedangkan input di luar `0`–`4` atau non-angka ditolak tanpa menghentikan program secara paksa.
