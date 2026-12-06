# Usulan Masalah

## 1. Konteks dan Pengguna
Program ini saya buat untuk dipakai di kelas perkuliahan atau sesi praktikum yang biasanya diikuti sekitar 20 sampai 50 mahasiswa. Penggunanya adalah dosen, asisten praktikum, atau tutor kelas yang perlu mencatat dan mengecek hasil kuis atau latihan harian setelah kelas selesai.

## 2. Masalah dan Cara Saat Ini
Saat ini, nilai kuis harian sering masih dicatat di kertas atau file catatan biasa secara terpisah. Masalahnya muncul ketika pengajar ingin langsung tahu gambaran hasil kelas hari itu, misalnya siapa saja yang nilainya sudah mencapai batas lulus, siapa yang harus remedial, berapa nilai rata-rata kelas, dan berapa nilai paling tinggi atau paling rendah. Kalau semua itu dihitung satu per satu dengan kalkulator atau dicek manual dari baris ke baris, pekerjaannya jadi lama dan gampang salah hitung.

## 3. Bukti Tahap Empathize
Dari pengalaman saya ikut kelas dan mengobrol singkat dengan seorang asisten praktikum di kampus, kendala yang paling sering terjadi bukan saat mahasiswa mengerjakan kuis, tetapi sesudah kuis dikumpulkan. Asisten sering perlu waktu tambahan hanya untuk menyortir kertas atau catatan nilai agar tahu siapa yang harus dipanggil remedial duluan, serta sering kewalahan saat ada mahasiswa yang datang menanyakan nilainya berdasarkan NIM di antara puluhan data lain.

## 4. Solusi dan Manfaat
Untuk membantu masalah itu, saya membuat program pencatat nilai kuis harian berbasis terminal memakai bahasa C di berkas `src/main.c`. Pengguna cukup memasukkan ID/NIM, nama, dan nilai angka dari `0` sampai `100`. Program langsung otomatis menentukan grade huruf (`A` sampai `E`) dan status (`Lulus` atau `Remedial`). Setelah itu, pengguna bisa langsung melihat tabel daftar nilai sekaligus rekap kelas dalam satu layar, mengurutkan nilai dari terbesar atau terkecil, dan mencari data mahasiswa lewat ID.

## 5. Batasan
Supaya pengerjaan tugas ini realistis dan sesuai materi yang baru saya pelajari sampai perulangan (looping), beberapa hal sengaja saya batasi:
- Data hanya disimpan sementara di memori selama program berjalan, belum disimpan ke file permanen.
- Kapasitas maksimal dibatasi 50 data mahasiswa.
- Nilai batas lulus (KKM) dibuat tetap `75.0`.
- Program selalu mulai dari `0` data tanpa tombol muat data contoh otomatis. Data contoh disiapkan terpisah di `data/contoh-data.txt` untuk diinput manual saat demo.
- Tampilan dibuat khusus di terminal saja tanpa jendela grafis.

## Rencana Singkat Data dan Cara Kerja
Data mahasiswa akan disimpan dalam array dari `struct Siswa` berkapasitas 50. Untuk mengurutkan nilai saya memakai cara tukar posisi berulang (*Bubble Sort*), sedangkan untuk mencari data berdasarkan ID saya memakai pengecekan satu per satu dari awal sampai akhir (*Linear Search*).
