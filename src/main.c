#include <stdio.h>
#include "fitur.h"

static void tampilkanMenu(int jumlahData) {
    printf("\n=============================================\n");
    printf("   PENCATAT NILAI KUIS / LATIHAN HARIAN\n");
    printf("=============================================\n");
    printf("Data tersimpan: %d / %d | KKM: %.1f\n", jumlahData, MAX_SISWA, KKM);
    printf("---------------------------------------------\n");
    printf("[1] Tambah Data Nilai\n");
    printf("[2] Tampilkan Daftar & Rekap Nilai\n");
    printf("[3] Urutkan Nilai (Peringkat / Remedial)\n");
    printf("[4] Cari Mahasiswa (berdasarkan ID)\n");
    printf("[0] Keluar\n");
    printf("---------------------------------------------\n");
}

int main(void) {
    Siswa data[MAX_SISWA];
    int n = 0;
    int pilihan = -1;

    do {
        tampilkanMenu(n);
        int st = bacaInt("Pilih menu [0-4]: ", &pilihan);
        if (st == 0) {
            printf("\nInput berakhir. Program ditutup.\n");
            break;
        }
        if (st != 1) {
            printf("Input tidak valid! Masukkan angka 0 sampai 4.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                tambahData(data, &n);
                break;
            case 2:
                printf("\n[Info] Fitur Tampilkan Daftar & Rekap Nilai belum diimplementasikan.\n");
                break;
            case 3:
                printf("\n[Info] Fitur Urutkan Nilai belum diimplementasikan.\n");
                break;
            case 4:
                printf("\n[Info] Fitur Cari Mahasiswa belum diimplementasikan.\n");
                break;
            case 0:
                printf("\nTerima kasih. Program selesai.\n");
                break;
            default:
                printf("Pilihan menu tidak tersedia! Pilih 0 sampai 4.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}
