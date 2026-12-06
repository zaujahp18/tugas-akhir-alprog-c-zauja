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

static void prosesUrutkan(Siswa data[], int n) {
    if (n == 0) {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    int opsi;
    printf("\nPilih urutan nilai:\n");
    printf("[1] Tertinggi ke Terendah (Descending)\n");
    printf("[2] Terendah ke Tertinggi (Ascending)\n");

    int st = bacaInt("Pilih opsi [1-2]: ", &opsi);
    if (st == 0) {
        return;
    }
    if (st != 1 || (opsi != 1 && opsi != 2)) {
        printf("Pilihan urutan tidak valid.\n");
        return;
    }

    urutkanNilai(data, n, opsi == 1);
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
                tampilkanRingkasanNilai(data, n);
                break;
            case 3:
                prosesUrutkan(data, n);
                break;
            case 4:
                cariSiswa(data, n);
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
