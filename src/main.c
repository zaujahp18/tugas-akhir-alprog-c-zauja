#include <stdio.h>
#include <string.h>

#define MAX_SISWA 50
#define KKM 75.0f

int main(void) {
    int jumlahData = 0;
    int pilihan = -1;
    char buf[32];
    char sisa;

    do {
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
        printf("Pilih menu [0-4]: ");

        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("\nInput berakhir. Program ditutup.\n");
            break;
        }
        if (strchr(buf, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
        }

        if (sscanf(buf, " %d %c", &pilihan, &sisa) != 1) {
            printf("Input tidak valid! Masukkan angka 0 sampai 4.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                printf("\n[Info] Fitur Tambah Data Nilai belum diimplementasikan.\n");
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
