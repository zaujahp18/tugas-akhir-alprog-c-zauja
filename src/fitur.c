#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "fitur.h"

static void bersihkanSisaBaris(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int bacaBarisAman(const char *prompt, char *buf, int ukuran) {
    if (prompt != NULL) {
        printf("%s", prompt);
    }
    if (fgets(buf, ukuran, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
        if (len > 0 && buf[len - 1] == '\r') {
            buf[--len] = '\0';
        }
        return 1;
    }

    bersihkanSisaBaris();
    return -1;
}

static int hanyaSpasi(const char *teks) {
    for (size_t i = 0; teks[i] != '\0'; i++) {
        if (!isspace((unsigned char)teks[i])) {
            return 0;
        }
    }
    return 1;
}

int bacaInt(const char *prompt, int *hasil) {
    char buf[64];
    char sisa;
    int status = bacaBarisAman(prompt, buf, sizeof(buf));
    if (status == 0) {
        return 0;
    }
    if (status == -1 || sscanf(buf, " %d %c", hasil, &sisa) != 1) {
        return -1;
    }
    return 1;
}

int bacaFloat(const char *prompt, float *hasil) {
    char buf[64];
    char sisa;
    int status = bacaBarisAman(prompt, buf, sizeof(buf));
    if (status == 0) {
        return 0;
    }
    if (status == -1 || sscanf(buf, " %f %c", hasil, &sisa) != 1) {
        return -1;
    }
    return 1;
}

int bacaTeks(const char *prompt, char *tujuan, int maxLen) {
    char buf[128];
    while (1) {
        int status = bacaBarisAman(prompt, buf, sizeof(buf));
        if (status == 0) {
            return 0;
        }
        if (status == -1 || (int)strlen(buf) >= maxLen) {
            printf("Input terlalu panjang (maksimal %d karakter).\n", maxLen - 1);
            continue;
        }
        if (hanyaSpasi(buf)) {
            printf("Input tidak boleh kosong.\n");
            continue;
        }
        strcpy(tujuan, buf);
        return 1;
    }
}

int cariIndexByID(const Siswa data[], int n, const char *id) {
    for (int i = 0; i < n; i++) {
        if (strcmp(data[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void isiStatusGrade(Siswa *s) {
    if (s->nilai >= 85.0f) {
        strcpy(s->grade, "A");
    } else if (s->nilai >= 75.0f) {
        strcpy(s->grade, "B");
    } else if (s->nilai >= 65.0f) {
        strcpy(s->grade, "C");
    } else if (s->nilai >= 50.0f) {
        strcpy(s->grade, "D");
    } else {
        strcpy(s->grade, "E");
    }

    if (s->nilai >= KKM) {
        strcpy(s->status, "Lulus");
    } else {
        strcpy(s->status, "Remedial");
    }
}

void tambahData(Siswa data[], int *n) {
    if (*n >= MAX_SISWA) {
        printf("\nPenyimpanan penuh! Maksimal %d data mahasiswa.\n", MAX_SISWA);
        return;
    }

    Siswa baru;
    printf("\n--- Tambah Data Nilai ---\n");

    while (1) {
        if (!bacaTeks("Masukkan ID/NIM : ", baru.id, sizeof(baru.id))) {
            return;
        }
        if (cariIndexByID(data, *n, baru.id) != -1) {
            printf("ID '%s' sudah terdaftar! Gunakan ID lain.\n", baru.id);
            continue;
        }
        break;
    }

    if (!bacaTeks("Masukkan Nama   : ", baru.nama, sizeof(baru.nama))) {
        return;
    }

    while (1) {
        int st = bacaFloat("Masukkan Nilai (0 - 100): ", &baru.nilai);
        if (st == 0) {
            return;
        }
        if (st != 1 || baru.nilai < 0.0f || baru.nilai > 100.0f) {
            printf("Nilai tidak valid! Masukkan angka antara 0.0 sampai 100.0.\n");
            continue;
        }
        break;
    }

    isiStatusGrade(&baru);
    data[*n] = baru;
    (*n)++;

    printf("Data berhasil ditambahkan: %s (%s) | Grade %s | %s\n",
           baru.nama, baru.id, baru.grade, baru.status);
}

void tampilkanRingkasanNilai(const Siswa data[], int n) {
    if (n == 0) {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    float total = 0.0f;
    int idxMax = 0;
    int idxMin = 0;
    int jumlahLulus = 0;

    printf("\n%-3s | %-10s | %-20s | %5s | %-5s | %-8s\n",
           "No", "ID", "Nama", "Nilai", "Grade", "Status");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-3d | %-10s | %-20.20s | %5.1f | %-5s | %-8s\n",
               i + 1, data[i].id, data[i].nama, data[i].nilai,
               data[i].grade, data[i].status);

        total += data[i].nilai;
        if (data[i].nilai > data[idxMax].nilai) {
            idxMax = i;
        }
        if (data[i].nilai < data[idxMin].nilai) {
            idxMin = i;
        }
        if (data[i].nilai >= KKM) {
            jumlahLulus++;
        }
    }

    int jumlahRemedial = n - jumlahLulus;
    float rataRata = total / n;
    float persenLulus = (jumlahLulus * 100.0f) / n;
    float persenRemedial = (jumlahRemedial * 100.0f) / n;

    printf("-----------------------------------------------------------------\n");
    printf("REKAP KELAS:\n");
    printf("- Total Mahasiswa : %d\n", n);
    printf("- Rata-rata Nilai : %.2f\n", rataRata);
    printf("- Nilai Tertinggi : %.2f (%s)\n", data[idxMax].nilai, data[idxMax].nama);
    printf("- Nilai Terendah  : %.2f (%s)\n", data[idxMin].nilai, data[idxMin].nama);
    printf("- Lulus (KKM %.0f)  : %d orang (%.1f%%)\n", KKM, jumlahLulus, persenLulus);
    printf("- Remedial (< %.0f) : %d orang (%.1f%%)\n", KKM, jumlahRemedial, persenRemedial);
}

void urutkanNilai(Siswa data[], int n, int descending) {
    if (n == 0) {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        int adaSwap = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            int perluSwap = descending
                                ? (data[j].nilai < data[j + 1].nilai)
                                : (data[j].nilai > data[j + 1].nilai);
            if (perluSwap) {
                Siswa temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
                adaSwap = 1;
            }
        }
        if (!adaSwap) {
            break;
        }
    }

    printf("\nData berhasil diurutkan (%s).\n",
           descending ? "Tertinggi ke Terendah" : "Terendah ke Tertinggi");
    tampilkanRingkasanNilai(data, n);
}

void cariSiswa(const Siswa data[], int n) {
    if (n == 0) {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    char idCari[15];
    if (!bacaTeks("\nMasukkan ID/NIM yang dicari: ", idCari, sizeof(idCari))) {
        return;
    }

    int idx = cariIndexByID(data, n, idCari);
    if (idx == -1) {
        printf("Data dengan ID '%s' tidak ditemukan.\n", idCari);
        return;
    }

    printf("\n--- Detail Mahasiswa ---\n");
    printf("ID     : %s\n", data[idx].id);
    printf("Nama   : %s\n", data[idx].nama);
    printf("Nilai  : %.2f\n", data[idx].nilai);
    printf("Grade  : %s\n", data[idx].grade);
    printf("Status : %s\n", data[idx].status);
}
