#include <stdio.h>
#include <string.h>

struct Siswa
{
    char id[15];
    char nama[50];
    float nilai;
    char grade;
    int lulus;
};

void buangEnter()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int cariPosisiID(struct Siswa data[], int jumlah, char idCari[])
{
    for (int i = 0; i < jumlah; i++)
    {
        if (strcmp(data[i].id, idCari) == 0)
        {
            return i;
        }
    }
    return -1;
}

char hitungGrade(float nilai)
{
    if (nilai >= 85)
    {
        return 'A';
    }
    else if (nilai >= 75)
    {
        return 'B';
    }
    else if (nilai >= 65)
    {
        return 'C';
    }
    else if (nilai >= 50)
    {
        return 'D';
    }
    else
    {
        return 'E';
    }
}

int tambahData(struct Siswa data[], int jumlah, float kkm)
{
    if (jumlah >= 50)
    {
        printf("\nData sudah penuh! Maksimal 50 mahasiswa.\n");
        return jumlah;
    }

    struct Siswa baru;
    int sudahBenar = 0;

    printf("\n--- Tambah Data Nilai ---\n");

    while (sudahBenar == 0)
    {
        printf("Masukkan ID/NIM : ");
        int cekID = scanf("%14s", baru.id);
        if (cekID == EOF)
        {
            return jumlah;
        }
        buangEnter();

        if (cariPosisiID(data, jumlah, baru.id) != -1)
        {
            printf("ID '%s' sudah ada! Pakai ID lain.\n", baru.id);
        }
        else
        {
            sudahBenar = 1;
        }
    }

    sudahBenar = 0;
    while (sudahBenar == 0)
    {
        printf("Masukkan Nama   : ");
        if (fgets(baru.nama, 50, stdin) == NULL)
        {
            return jumlah;
        }

        int ketemuEnter = 0;
        for (int i = 0; baru.nama[i] != '\0'; i++)
        {
            if (baru.nama[i] == '\n' || baru.nama[i] == '\r')
            {
                baru.nama[i] = '\0';
                ketemuEnter = 1;
            }
        }
        if (ketemuEnter == 0)
        {
            buangEnter();
        }

        if (baru.nama[0] == '\0')
        {
            printf("Nama tidak boleh kosong.\n");
        }
        else
        {
            sudahBenar = 1;
        }
    }

    sudahBenar = 0;
    while (sudahBenar == 0)
    {
        printf("Masukkan Nilai (0 - 100): ");
        int cekNilai = scanf("%f", &baru.nilai);
        if (cekNilai == EOF)
        {
            return jumlah;
        }
        buangEnter();

        if (cekNilai != 1 || baru.nilai < 0 || baru.nilai > 100)
        {
            printf("Nilai salah! Masukkan angka 0 sampai 100.\n");
        }
        else
        {
            sudahBenar = 1;
        }
    }

    baru.grade = hitungGrade(baru.nilai);
    if (baru.nilai >= kkm)
    {
        baru.lulus = 1;
    }
    else
    {
        baru.lulus = 0;
    }

    data[jumlah] = baru;
    jumlah++;

    if (baru.lulus == 1)
    {
        printf("Data berhasil disimpan: %s (%s) | Grade %c | Lulus\n",
               baru.nama, baru.id, baru.grade);
    }
    else
    {
        printf("Data berhasil disimpan: %s (%s) | Grade %c | Remedial\n",
               baru.nama, baru.id, baru.grade);
    }

    return jumlah;
}

void tampilkanData(struct Siswa data[], int jumlah, float kkm)
{
    if (jumlah == 0)
    {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    float totalNilai = 0;
    int posisiTertinggi = 0;
    int posisiTerendah = 0;
    int jumlahLulus = 0;

    printf("\nNo  | ID         | Nama                 | Nilai | Grade | Status\n");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++)
    {
        printf("%-3d | %-10s | %-20s | %5.1f | %-5c | ",
               i + 1, data[i].id, data[i].nama, data[i].nilai, data[i].grade);

        if (data[i].lulus == 1)
        {
            printf("Lulus\n");
            jumlahLulus++;
        }
        else
        {
            printf("Remedial\n");
        }

        totalNilai += data[i].nilai;

        if (data[i].nilai > data[posisiTertinggi].nilai)
        {
            posisiTertinggi = i;
        }
        if (data[i].nilai < data[posisiTerendah].nilai)
        {
            posisiTerendah = i;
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
    printf("- Lulus (KKM %.0f)  : %d orang (%.1f%%)\n", kkm, jumlahLulus, persenLulus);
    printf("- Remedial (< %.0f) : %d orang (%.1f%%)\n", kkm, jumlahRemedial, persenRemedial);
}

void urutkanData(struct Siswa data[], int jumlah, int urutan, float kkm)
{
    if (jumlah == 0)
    {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    struct Siswa tukar;

    for (int i = 0; i < jumlah - 1; i++)
    {
        for (int j = 0; j < jumlah - 1 - i; j++)
        {
            if (urutan == 1)
            {
                if (data[j].nilai < data[j + 1].nilai)
                {
                    tukar = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = tukar;
                }
            }
            else
            {
                if (data[j].nilai > data[j + 1].nilai)
                {
                    tukar = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = tukar;
                }
            }
        }
    }

    if (urutan == 1)
    {
        printf("\nData diurutkan dari nilai terbesar ke terkecil.\n");
    }
    else
    {
        printf("\nData diurutkan dari nilai terkecil ke terbesar.\n");
    }

    tampilkanData(data, jumlah, kkm);
}

void cariData(struct Siswa data[], int jumlah)
{
    if (jumlah == 0)
    {
        printf("\nBelum ada data tersimpan.\n");
        return;
    }

    char idCari[15];
    printf("\nMasukkan ID/NIM yang dicari: ");
    int cek = scanf("%14s", idCari);
    if (cek == EOF)
    {
        return;
    }
    buangEnter();

    int posisi = cariPosisiID(data, jumlah, idCari);
    if (posisi == -1)
    {
        printf("Data dengan ID '%s' tidak ditemukan.\n", idCari);
        return;
    }

    printf("\n--- Detail Mahasiswa ---\n");
    printf("ID     : %s\n", data[posisi].id);
    printf("Nama   : %s\n", data[posisi].nama);
    printf("Nilai  : %.2f\n", data[posisi].nilai);
    printf("Grade  : %c\n", data[posisi].grade);
    if (data[posisi].lulus == 1)
    {
        printf("Status : Lulus\n");
    }
    else
    {
        printf("Status : Remedial\n");
    }
}

int main()
{
    struct Siswa data[50];
    int jumlah = 0;
    float kkm = 75.0;
    int pilihan = -1;
    int urutan;

    do
    {
        printf("\n=============================================\n");
        printf("   PENCATAT NILAI KUIS / LATIHAN HARIAN\n");
        printf("=============================================\n");
        printf("Data tersimpan: %d / 50 | KKM: %.1f\n", jumlah, kkm);
        printf("---------------------------------------------\n");
        printf("[1] Tambah Data Nilai\n");
        printf("[2] Tampilkan Daftar dan Rekap Nilai\n");
        printf("[3] Urutkan Nilai\n");
        printf("[4] Cari Mahasiswa\n");
        printf("[0] Keluar\n");
        printf("---------------------------------------------\n");
        printf("Pilih menu [0-4]: ");

        int cek = scanf("%d", &pilihan);
        if (cek == EOF)
        {
            printf("\nInput selesai. Program ditutup.\n");
            break;
        }
        buangEnter();

        if (cek != 1)
        {
            printf("Input salah! Masukkan angka 0 sampai 4.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan)
        {
            case 1:
                jumlah = tambahData(data, jumlah, kkm);
                break;
            case 2:
                tampilkanData(data, jumlah, kkm);
                break;
            case 3:
                if (jumlah == 0)
                {
                    printf("\nBelum ada data tersimpan.\n");
                }
                else
                {
                    printf("\nPilih urutan nilai:\n");
                    printf("[1] Nilai Terbesar ke Terkecil\n");
                    printf("[2] Nilai Terkecil ke Terbesar\n");
                    printf("Pilih urutan [1-2]: ");

                    int cekUrutan = scanf("%d", &urutan);
                    if (cekUrutan == EOF)
                    {
                        break;
                    }
                    buangEnter();

                    if (cekUrutan != 1 || (urutan != 1 && urutan != 2))
                    {
                        printf("Pilihan urutan salah.\n");
                    }
                    else
                    {
                        urutkanData(data, jumlah, urutan, kkm);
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
