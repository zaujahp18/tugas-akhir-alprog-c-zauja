# Pengujian Program

Pengujian dilakukan untuk memastikan kode yang telah diimplementasikan pada `src/` berjalan sesuai rencana pada [rancangan.md](rancangan.md).

## Lingkungan Pengujian
- **Kompilator:** `gcc` (MinGW-W64 16.2.0) dengan perintah:
  ```bash
  gcc -Wall -Wextra -Werror src/main.c src/fitur.c -o build/test.exe
  ```
  Seluruh tahap kompilasi (`Tahap 1` sampai `Tahap 4`) selesai dengan status bersih tanpa *warning* maupun *error*.
- **Catatan Eksekusi pada Perangkat Windows:** Pada laptop Windows yang digunakan, file `.exe` lokal tidak dapat dijalankan langsung dari PowerShell/CMD karena diblokir oleh kebijakan *Device Guard / Application Control*. Oleh karena itu, pengujian interaktif secara langsung dilakukan melalui lingkungan non-Win32 seperti GitHub Codespaces atau OnlineGDB tanpa mengubah pengaturan keamanan laptop.
- **Data Uji:** Menggunakan 5 data simulasi di [contoh-data.txt](../data/contoh-data.txt) (`M001` sampai `M005`).

## Rencana dan Kasus Uji (6 Skenario)

| No | Skenario Uji | Masukan / Kondisi | Hasil yang Diharapkan |
| :-: | :--- | :--- | :--- |
| 1 | Data masih kosong (`n = 0`) | Program baru dibuka (`0 / 50`), pilih menu `[2]`, `[3]`, atau `[4]`. | Menampilkan pesan `Belum ada data tersimpan.` dan kembali ke menu utama. |
| 2 | Input normal & tampilkan rekap | Input 5 data dari `data/contoh-data.txt` lewat `[1]`, lalu pilih `[2]`. | Grade dan status terisi otomatis. Menu `[2]` menampilkan 5 baris tabel dan rekap: rata-rata `74.00`, tertinggi `92.50 (Dewi Anggraini)`, terendah `45.00 (Eka Saputra)`, lulus `3 orang (60.0%)`, remedial `2 orang (40.0%)`. |
| 3 | Cari ID yang tersedia | Pilih `[4]`, masukkan ID `M003`. | Menampilkan detail `M003` (`Citra Lestari`, nilai `76.00`, grade `B`, status `Lulus`). |
| 4 | Cari ID yang tidak tersedia | Pilih `[4]`, masukkan ID `M999`. | Menampilkan pesan `Data dengan ID 'M999' tidak ditemukan.` |
| 5 | Pengurutan dari data acak | Pilih `[3]` opsi `1` (Descending), lalu ulangi `[3]` opsi `2` (Ascending). | Opsi `1` mengurutkan `92.5` → `45.0`; opsi `2` mengurutkan `45.0` → `92.5`, dan langsung menampilkan tabel beserta rekap. |
| 6 | Validasi input salah & batas penuh | Menu `9` atau `x`; nilai `-10`, `105`, atau `abc`; ID duplikat `M001`; atau tambah data ke-51 saat array penuh (`50`). | Semua input salah ditolak dengan pesan jelas tanpa *crash* atau *infinite loop*; input ke-51 ditolak dengan pesan kapasitas penuh. |

## Ringkasan Hasil Pemeriksaan
- Kompilasi seluruh modul (`main.c` dan `fitur.c`) dengan `-Wall -Wextra -Werror` lulus tanpa peringatan.
- Mekanisme pembacaan input melalui `fgets` + `sscanf` dan pembersihan sisa baris memastikan program tetap stabil ketika menerima input non-angka maupun teks yang melebihi batas panjang field.
