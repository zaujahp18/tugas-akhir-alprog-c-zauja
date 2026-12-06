# Usulan Masalah

## Latar Belakang
Pada perkuliahan atau sesi praktikum yang pesertanya sekitar 20 sampai 50 mahasiswa, nilai kuis atau latihan harian masih sering dicatat seadanya di kertas atau catatan terpisah. Biasanya masalah baru terasa setelah kuis selesai dan harus merekap hasilnya dengan cepat—misalnya menghitung rata-rata kelas, mencari siapa yang nilainya paling tinggi atau paling rendah, mengurutkan nilai untuk memisahkan peserta yang tuntas dan yang perlu remedial, serta mengecek nilai mahasiswa tertentu lewat NIM atau ID-nya.

Kalau semua itu dihitung manual satu per satu, prosesnya cukup makan waktu dan gampang keliru, apalagi kalau datanya sudah puluhan mahasiswa.

## Solusi yang Diusulkan
Untuk membantu evaluasi kuis harian tersebut, saya berencana membuat program berbasis terminal (CLI) menggunakan bahasa C yang ringan dan langsung fokus ke pencatatan satu daftar nilai kuis aktif.

Rencana fitur yang akan dibangun:
1. **Input dan validasi data nilai:** Pengguna memasukkan ID/NIM (harus unik), nama mahasiswa, dan nilai (`0.0`–`100.0`). Setelah valid, sistem akan langsung menentukan grade (`A`–`E`) dan status kelulusan (`Lulus` jika nilai `>= 75.0`, `Remedial` jika `< 75.0`).
2. **Tampilan daftar dan rekap dalam satu layar:** Daripada memisah menu tabel dan menu statistik, keduanya akan digabung dalam satu menu agar pengguna bisa langsung melihat tabel nilai sekaligus ringkasan kelas (total peserta, rata-rata, nilai tertinggi & terendah, serta jumlah dan persentase kelulusan/remedial).
3. **Pengurutan nilai:** Pengguna dapat mengurutkan data berdasarkan nilai dari tertinggi ke terendah (*descending*) untuk melihat peringkat, atau dari terendah ke tertinggi (*ascending*) untuk melihat daftar remedial, lalu hasilnya langsung ditampilkan bersama rekapnya.
4. **Pencarian data berdasarkan ID:** Pengguna dapat mencari data satu mahasiswa memakai ID/NIM untuk melihat detail nilai, grade, dan statusnya.

## Ruang Lingkup dan Batasan
Supaya pengerjaannya tetap terarah dan sesuai cakupan materi Algoritma dan Pemrograman C, proyek ini dibatasi sejak awal sebagai berikut:
- Penyimpanan data dilakukan di memori sementara (*in-memory*) memakai `array of struct` dengan kapasitas maksimal **50 mahasiswa**.
- Nilai KKM ditetapkan tetap sebesar **`75.0`**.
- Program hanya mengelola 1 daftar nilai aktif dalam satu kali jalan dan selalu dimulai dari `0` data (tanpa fitur muat data contoh otomatis di menu, tanpa GUI, dan tanpa database).
- Data simulasi untuk keperluan demo nantinya disiapkan di berkas terpisah agar bisa diinput secara manual saat pengujian.
