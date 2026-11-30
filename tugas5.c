#include <stdio.h>
#include <string.h>

struct Entri {
    char kata[30];
    char definisi[120];
};

struct Entri *cariKata(struct Entri kamus[], int jumlah, char dicari[]) {
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(kamus[i].kata, dicari) == 0)
            return &kamus[i];
    }
    return NULL;
}

int main(void) {
    struct Entri kamus[5] = {
        {"struct",   "Tipe data bentukan yang mengelompokkan beberapa anggota bertipe berbeda."},
        {"array",    "Kumpulan elemen bertipe sama yang diakses dengan indeks."},
        {"pointer",  "Variabel yang menyimpan alamat memori variabel lain."},
        {"fungsi",   "Bagian program bernama yang menjalankan tugas tertentu."},
        {"file",     "Tempat penyimpanan data di media penyimpanan yang dapat dibaca dan ditulis."}
    };
    int jumlah = 5;
    char dicari[30];
    struct Entri *hasil;

    printf("KAMUS PEMROGRAMAN (ketik 'keluar' untuk berhenti)\n");
    while (1) {
        printf("\nMasukkan kata: ");
        if (fgets(dicari, sizeof dicari, stdin) == NULL)
            break;
        dicari[strcspn(dicari, "\n")] = '\0';
        if (strcmp(dicari, "keluar") == 0)
            break;

        hasil = cariKata(kamus, jumlah, dicari);
        if (hasil != NULL)
            printf("%s: %s\n", hasil->kata, hasil->definisi);
        else
            printf("Kata \"%s\" tidak ditemukan.\n", dicari);
    }
    return 0;
}