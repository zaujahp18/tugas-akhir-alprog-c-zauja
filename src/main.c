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
