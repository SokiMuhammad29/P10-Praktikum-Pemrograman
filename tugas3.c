#include <stdio.h>

struct Tanggal {
    int tanggal, bulan, tahun;
};

int kabisat(int tahun) {
    if ((tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0)
        return 1;
    return 0;
}

int hariDalamBulan(int bulan, int tahun) {
    int hari[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (bulan == 2 && kabisat(tahun))
        return 29;
    return hari[bulan - 1];
}

int tanggalValid(struct Tanggal t) {
    if (t.tahun < 1 || t.bulan < 1 || t.bulan > 12)
        return 0;
    if (t.tanggal < 1 || t.tanggal > hariDalamBulan(t.bulan, t.tahun))
        return 0;
    return 1;
}

long nomorHari(struct Tanggal t) {
    long y = t.tahun - 1;
    long total = y * 365 + y / 4 - y / 100 + y / 400;

    for (int b = 1; b < t.bulan; b++)
        total += hariDalamBulan(b, t.tahun);
    total += t.tanggal;
    return total;
}

int main(void) {
    struct Tanggal t1, t2;
    long selisih;

    printf("Masukkan tanggal pertama (dd-mm-yyyy): ");
    if (scanf("%d-%d-%d", &t1.tanggal, &t1.bulan, &t1.tahun) != 3) {
        printf("Format input tidak valid.\n");
        return 1;
    }
    printf("Masukkan tanggal kedua   (dd-mm-yyyy): ");
    if (scanf("%d-%d-%d", &t2.tanggal, &t2.bulan, &t2.tahun) != 3) {
        printf("Format input tidak valid.\n");
        return 1;
    }
    if (!tanggalValid(t1) || !tanggalValid(t2)) {
        printf("Tanggal tidak valid.\n");
        return 1;
    }

    selisih = nomorHari(t2) - nomorHari(t1);
    if (selisih < 0)
        selisih = -selisih;
    printf("Selisih: %ld hari\n", selisih);
    return 0;
}