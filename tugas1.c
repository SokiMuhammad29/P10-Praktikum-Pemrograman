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

struct Tanggal tanggalBesok(struct Tanggal t) {
    t.tanggal++;
    if (t.tanggal > hariDalamBulan(t.bulan, t.tahun)) {
        t.tanggal = 1;
        t.bulan++;
        if (t.bulan > 12) {
            t.bulan = 1;
            t.tahun++;
        }
    }
    return t;
}

int main(void) {
    struct Tanggal hariIni, besok;

    printf("Masukkan tanggal (dd-mm-yyyy): ");
    if (scanf("%d-%d-%d", &hariIni.tanggal, &hariIni.bulan, &hariIni.tahun) != 3) {
        printf("Format input tidak valid.\n");
        return 1;
    }
    if (!tanggalValid(hariIni)) {
        printf("Tanggal tidak valid.\n");
        return 1;
    }

    besok = tanggalBesok(hariIni);
    printf("Tanggal besok: %02d-%02d-%04d\n", besok.tanggal, besok.bulan, besok.tahun);
    return 0;
}