#ifndef FITUR_H
#define FITUR_H

#define MAX_SISWA 50
#define KKM 75.0f

typedef struct {
    char id[15];
    char nama[50];
    float nilai;
    char grade[3];
    char status[12];
} Siswa;

/* Helper input aman */
int bacaInt(const char *prompt, int *hasil);
int bacaFloat(const char *prompt, float *hasil);
int bacaTeks(const char *prompt, char *tujuan, int maxLen);

/* Fungsi fitur */
int cariIndexByID(const Siswa data[], int n, const char *id);
void isiStatusGrade(Siswa *s);
void tambahData(Siswa data[], int *n);
void tampilkanRingkasanNilai(const Siswa data[], int n);
void urutkanNilai(Siswa data[], int n, int descending);
void cariSiswa(const Siswa data[], int n);

#endif
