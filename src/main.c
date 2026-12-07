#include <stdio.h>
#include <string.h>

#define MAX_DATA 50
#define KKM 75.0f

typedef struct {
    char id[15];
    char nama[50];
    float nilai;
    char grade[3];
    char status[12];
} Siswa;

void buangEnter(void) {
    int huruf;
    while ((huruf = getchar()) != '\n' && huruf != EOF) {
    }
}

int bacaTeks(char teks[], int ukuran) {
    int panjang;
    int adaEnter = 0;

    if (fgets(teks, ukuran, stdin) == NULL) {
        return 0;
    }

    panjang = strlen(teks);
    if (panjang > 0 && teks[panjang - 1] == '\n') {
        adaEnter = 1;
        teks[panjang - 1] = '\0';
        panjang--;
    }
    if (panjang > 0 && teks[panjang - 1] == '\r') {
        teks[panjang - 1] = '\0';
    }
    if (adaEnter == 0) {
        buangEnter();
    }

    return 1;
}

int cariPosisiID(Siswa data[], int jumlah, char idCari[]) {
    int i;
    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].id, idCari) == 0) {
            return i;
        }
    }
    return -1;
}

Siswa isiGradeStatus(Siswa s) {
    if (s.nilai >= 85.0f) {
        strcpy(s.grade, "A");
    } else if (s.nilai >= 75.0f) {
        strcpy(s.grade, "B");
    } else if (s.nilai >= 65.0f) {
        strcpy(s.grade, "C");
    } else if (s.nilai >= 50.0f) {
        strcpy(s.grade, "D");
    } else {
        strcpy(s.grade, "E");
    }

    if (s.nilai >= KKM) {
        strcpy(s.status, "Lulus");
    } else {
        strcpy(s.status, "Remedial");
    }

    return s;
}

int tambahData(Siswa data[], int jumlah) {
    if (jumlah >= MAX_DATA) {
        printf("\nData sudah penuh! Maksimal %d mahasiswa.\n", MAX_DATA);
        return jumlah;
    }

    Siswa baru;
    int sudahBenar = 0;

    printf("\n--- Tambah Data Nilai ---\n");

    while (sudahBenar == 0) {
        printf("Masukkan ID/NIM : ");
        if (bacaTeks(baru.id, sizeof(baru.id)) == 0) {
            return jumlah;
        }

        if (strlen(baru.id) == 0) {
            printf("ID tidak boleh kosong.\n");
        } else if (cariPosisiID(data, jumlah, baru.id) != -1) {
            printf("ID '%s' sudah ada! Pakai ID lain.\n", baru.id);
        } else {
            sudahBenar = 1;
        }
    }

    sudahBenar = 0;
    while (sudahBenar == 0) {
        printf("Masukkan Nama   : ");
        if (bacaTeks(baru.nama, sizeof(baru.nama)) == 0) {
            return jumlah;
        }

        if (strlen(baru.nama) == 0) {
            printf("Nama tidak boleh kosong.\n");
        } else {
            sudahBenar = 1;
        }
    }

    sudahBenar = 0;
    while (sudahBenar == 0) {
        printf("Masukkan Nilai (0 - 100): ");
        int cek = scanf("%f", &baru.nilai);
        if (cek == EOF) {
            return jumlah;
        }
        buangEnter();

        if (cek != 1 || baru.nilai < 0.0f || baru.nilai > 100.0f) {
            printf("Nilai salah! Masukkan angka 0 sampai 100.\n");
        } else {
            sudahBenar = 1;
        }
    }

    baru = isiGradeStatus(baru);
    data[jumlah] = baru;
    jumlah++;

    printf("Data berhasil disimpan: %s (%s) | Grade %s | %s\n",
           baru.nama, baru.id, baru.grade, baru.status);

    return jumlah;
}

void tampilkanData(Siswa data[], int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    float totalNilai = 0.0f;
    int posisiTertinggi = 0;
    int posisiTerendah = 0;
    int jumlahLulus = 0;
    int i;

    printf("\n%-3s | %-10s | %-20s | %5s | %-5s | %-8s\n",
           "No", "ID", "Nama", "Nilai", "Grade", "Status");
    printf("-----------------------------------------------------------------\n");

    for (i = 0; i < jumlah; i++) {
        printf("%-3d | %-10s | %-20s | %5.1f | %-5s | %-8s\n",
               i + 1, data[i].id, data[i].nama, data[i].nilai,
               data[i].grade, data[i].status);

        totalNilai = totalNilai + data[i].nilai;
        if (data[i].nilai > data[posisiTertinggi].nilai) {
            posisiTertinggi = i;
        }
        if (data[i].nilai < data[posisiTerendah].nilai) {
            posisiTerendah = i;
        }
        if (data[i].nilai >= KKM) {
            jumlahLulus++;
        }
    }

    int jumlahRemedial = jumlah - jumlahLulus;
    float rataRata = totalNilai / jumlah;
    float persenLulus = (jumlahLulus * 100.0f) / jumlah;
    float persenRemedial = (jumlahRemedial * 100.0f) / jumlah;

    printf("-----------------------------------------------------------------\n");
    printf("REKAP NILAI KELAS:\n");
    printf("- Total Mahasiswa : %d\n", jumlah);
    printf("- Rata-rata Nilai : %.2f\n", rataRata);
    printf("- Nilai Tertinggi : %.2f (%s)\n", data[posisiTertinggi].nilai, data[posisiTertinggi].nama);
    printf("- Nilai Terendah  : %.2f (%s)\n", data[posisiTerendah].nilai, data[posisiTerendah].nama);
    printf("- Lulus (KKM %.0f)  : %d orang (%.1f%%)\n", KKM, jumlahLulus, persenLulus);
    printf("- Remedial (< %.0f) : %d orang (%.1f%%)\n", KKM, jumlahRemedial, persenRemedial);
}

void urutkanData(Siswa data[], int jumlah, int urutan) {
    if (jumlah == 0) {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    int i, j;
    Siswa tukar;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (urutan == 1) {
                if (data[j].nilai < data[j + 1].nilai) {
                    tukar = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = tukar;
                }
            } else {
                if (data[j].nilai > data[j + 1].nilai) {
                    tukar = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = tukar;
                }
            }
        }
    }

    if (urutan == 1) {
        printf("\nData diurutkan dari nilai terbesar ke terkecil.\n");
    } else {
        printf("\nData diurutkan dari nilai terkecil ke terbesar.\n");
    }
    tampilkanData(data, jumlah);
}

void cariData(Siswa data[], int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    char idCari[15];
    printf("\nMasukkan ID/NIM yang dicari: ");
    if (bacaTeks(idCari, sizeof(idCari)) == 0) {
        return;
    }

    int posisi = cariPosisiID(data, jumlah, idCari);
    if (posisi == -1) {
        printf("Data dengan ID '%s' tidak ditemukan.\n", idCari);
        return;
    }

    printf("\n--- Detail Mahasiswa ---\n");
    printf("ID     : %s\n", data[posisi].id);
    printf("Nama   : %s\n", data[posisi].nama);
    printf("Nilai  : %.2f\n", data[posisi].nilai);
    printf("Grade  : %s\n", data[posisi].grade);
    printf("Status : %s\n", data[posisi].status);
}

int main(void) {
    Siswa data[MAX_DATA];
    int jumlah = 0;
    int pilihan = -1;
    int urutan;

    do {
        printf("\n=============================================\n");
        printf("   PENCATAT NILAI KUIS / LATIHAN HARIAN\n");
        printf("=============================================\n");
        printf("Data tersimpan: %d / %d | KKM: %.1f\n", jumlah, MAX_DATA, KKM);
        printf("---------------------------------------------\n");
        printf("[1] Tambah Data Nilai\n");
        printf("[2] Tampilkan Daftar dan Rekap Nilai\n");
        printf("[3] Urutkan Nilai\n");
        printf("[4] Cari Mahasiswa\n");
        printf("[0] Keluar\n");
        printf("---------------------------------------------\n");
        printf("Pilih menu [0-4]: ");

        int cek = scanf("%d", &pilihan);
        if (cek == EOF) {
            printf("\nInput selesai. Program ditutup.\n");
            break;
        }
        buangEnter();

        if (cek != 1) {
            printf("Input salah! Masukkan angka 0 sampai 4.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                jumlah = tambahData(data, jumlah);
                break;
            case 2:
                tampilkanData(data, jumlah);
                break;
            case 3:
                if (jumlah == 0) {
                    printf("\nBelum ada data tersimpan.\n");
                } else {
                    printf("\nPilih urutan nilai:\n");
                    printf("[1] Nilai Terbesar ke Terkecil\n");
                    printf("[2] Nilai Terkecil ke Terbesar\n");
                    printf("Pilih urutan [1-2]: ");

                    int cekUrutan = scanf("%d", &urutan);
                    if (cekUrutan == EOF) {
                        break;
                    }
                    buangEnter();

                    if (cekUrutan != 1 || (urutan != 1 && urutan != 2)) {
                        printf("Pilihan urutan salah.\n");
                    } else {
                        urutkanData(data, jumlah, urutan);
                    }
                }
                break;
            case 4:
                cariData(data, jumlah);
                break;
            case 0:
                printf("\nTerima kasih. Program selesai.\n");
                break;
            default:
                printf("Menu tidak ada! Pilih angka 0 sampai 4.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}
