#include <stdio.h>
#include <string.h>

#define NAMA_FILE "mahasiswa.txt"

struct Mahasiswa {
    int nim;
    char nama[40];
    float ipk;
};

void bersihkanBaris(void) {
    int ch;

    while ((ch = fgetc(stdin)) != '\n' && ch != EOF) { }
}

int ambilByNIM(int nim, struct Mahasiswa *hasil) {
    FILE *file = fopen(NAMA_FILE, "r");
    struct Mahasiswa m;
    int ch, ketemu = 0;

    if (file == NULL)
        return -1;

    while (fscanf(file, "%d;%39[^;];%f", &m.nim, m.nama, &m.ipk) == 3) {
        if (m.nim == nim) {
            *hasil = m;
            ketemu = 1;
            break;
        }
        while ((ch = fgetc(file)) != '\n' && ch != EOF) { }
    }
    fclose(file);
    return ketemu;
}

void tambahData(void) {
    struct Mahasiswa m, ada;
    FILE *file;

    printf("NIM  : ");
    if (scanf("%d", &m.nim) != 1) {
        printf("NIM harus berupa angka.\n");
        bersihkanBaris();
        return;
    }
    bersihkanBaris();

    if (ambilByNIM(m.nim, &ada) == 1) {
        printf("NIM %d sudah terdaftar.\n", m.nim);
        return;
    }

    printf("Nama : ");
    if (fgets(m.nama, sizeof m.nama, stdin) == NULL)
        return;
    m.nama[strcspn(m.nama, "\n")] = '\0';
    if (m.nama[0] == '\0' || strchr(m.nama, ';') != NULL) {
        printf("Nama tidak boleh kosong dan tidak boleh memuat tanda titik koma.\n");
        return;
    }

    printf("IPK  : ");
    if (scanf("%f", &m.ipk) != 1 || m.ipk < 0 || m.ipk > 4) {
        printf("IPK harus berupa angka 0 sampai 4.\n");
        bersihkanBaris();
        return;
    }
    bersihkanBaris();

    file = fopen(NAMA_FILE, "a");
    if (file == NULL) {
        perror("File gagal dibuka");
        return;
    }
    fprintf(file, "%d;%s;%.2f\n", m.nim, m.nama, m.ipk);
    fclose(file);
    printf("Data berhasil ditambahkan.\n");
}

void tampilSemua(void) {
    FILE *file = fopen(NAMA_FILE, "r");
    struct Mahasiswa m;
    int ch, jumlah = 0;

    if (file == NULL) {
        printf("File %s belum tersedia atau gagal dibuka.\n", NAMA_FILE);
        return;
    }

    printf("NIM | NAMA | IPK\n");
    while (fscanf(file, "%d;%39[^;];%f", &m.nim, m.nama, &m.ipk) == 3) {
        printf("%d | %s | %.2f\n", m.nim, m.nama, m.ipk);
        jumlah++;
        while ((ch = fgetc(file)) != '\n' && ch != EOF) { }
    }
    fclose(file);

    if (jumlah == 0)
        printf("(belum ada data)\n");
}

void cariData(void) {
    struct Mahasiswa m;
    int nim, status;

    printf("Masukkan NIM yang dicari: ");
    if (scanf("%d", &nim) != 1) {
        printf("NIM harus berupa angka.\n");
        bersihkanBaris();
        return;
    }
    bersihkanBaris();

    status = ambilByNIM(nim, &m);
    if (status == -1)
        printf("File %s belum tersedia atau gagal dibuka.\n", NAMA_FILE);
    else if (status == 0)
        printf("NIM %d tidak ditemukan.\n", nim);
    else
        printf("Ditemukan: %d | %s | %.2f\n", m.nim, m.nama, m.ipk);
}

int main(void) {
    int pilihan;

    do {
        printf("\n=== DATA MAHASISWA ===\n");
        printf("1. Tambah data\n");
        printf("2. Tampilkan semua data\n");
        printf("3. Cari berdasarkan NIM\n");
        printf("0. Keluar\n");
        printf("Pilihan: ");
        if (scanf("%d", &pilihan) != 1) {
            bersihkanBaris();
            pilihan = -1;
        } else {
            bersihkanBaris();
        }

        switch (pilihan) {
            case 1: tambahData(); break;
            case 2: tampilSemua(); break;
            case 3: cariData(); break;
            case 0: printf("Program selesai.\n"); break;
            default: printf("Pilihan tidak tersedia.\n");
        }
    } while (pilihan != 0);

    return 0;
}