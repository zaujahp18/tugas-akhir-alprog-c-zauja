# Catatan Penggunaan AI

Berkas ini mencatat bagian pekerjaan yang dibantu oleh asisten AI selama penyusunan proyek *Sistem Pencatat Nilai Kuis / Latihan Harian (CLI)*.

## Peran Asisten AI
1. **Penyusunan rancangan dan dokumentasi awal:** Membantu merapikan perumusan masalah dan rancangan teknis di `docs/usulan-masalah.md` dan `docs/rancangan.md`, termasuk penyederhanaan tampilan menjadi satu menu terpadu serta pemisahan file `main.c`, `fitur.h`, dan `fitur.c`.
2. **Implementasi kode secara bertahap:** Membantu menulis kode kerangka awal menu (`Tahap 1`), definisi `struct Siswa` beserta validasi input `fgets` + `sscanf` (`Tahap 2`), tampilan daftar dan rekap (`Tahap 3`), serta pengurutan dan pencarian (`Tahap 4`).
3. **Pemeriksaan kompilasi dan diagnosa kendala:** Membantu memeriksa hasil kompilasi (`gcc -Wall -Wextra -Werror`) dan menjelaskan penyebab terblokirnya file `.exe` lokal oleh kebijakan Device Guard Windows beserta opsi menjalankannya melalui GitHub Codespaces atau OnlineGDB.
4. **Penyusunan dokumentasi lanjutan:** Membantu menyusun draf dokumentasi pengujian, catatan proses, dan laporan akhir di folder `docs/`.

## Tinjauan dan Keputusan Penulis
- Penulis menetapkan batasan masalah, menyetujui penyederhanaan fitur dari rancangan awal, serta menentukan agar penulisan kode dan commit ke GitHub dikerjakan bertahap.
- Penulis membaca dan memeriksa langsung isi berkas di `src/` dan `docs/`, mencoba menjalankan program di lingkungan eksekusi yang tersedia, serta memastikan seluruh isi dokumentasi sesuai dengan keadaan proyek yang sebenarnya.
