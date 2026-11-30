#include <stdio.h>

struct Waktu {
    int jam, menit, detik;
};

int waktuValid(struct Waktu w) {
    if (w.jam < 0 || w.jam > 23) return 0;
    if (w.menit < 0 || w.menit > 59) return 0;
    if (w.detik < 0 || w.detik > 59) return 0;
    return 1;
}

int keDetik(struct Waktu w) {
    return w.jam * 3600 + w.menit * 60 + w.detik;
}

struct Waktu dariDetik(int total) {
    struct Waktu w;

    w.jam = total / 3600;
    w.menit = (total % 3600) / 60;
    w.detik = total % 60;
    return w;
}

struct Waktu selisihWaktu(struct Waktu awal, struct Waktu akhir) {
    return dariDetik(keDetik(akhir) - keDetik(awal));
}

int main(void) {
    struct Waktu w1, w2, selisih;

    printf("Masukkan waktu pertama (hh:mm:ss): ");
    if (scanf("%d:%d:%d", &w1.jam, &w1.menit, &w1.detik) != 3) {
        printf("Format input tidak valid.\n");
        return 1;
    }
    printf("Masukkan waktu kedua   (hh:mm:ss): ");
    if (scanf("%d:%d:%d", &w2.jam, &w2.menit, &w2.detik) != 3) {
        printf("Format input tidak valid.\n");
        return 1;
    }

    if (!waktuValid(w1) || !waktuValid(w2)) {
        printf("Waktu tidak valid.\n");
        return 1;
    }
    if (keDetik(w2) < keDetik(w1)) {
        printf("Waktu kedua tidak boleh lebih awal dari waktu pertama.\n");
        return 1;
    }

    selisih = selisihWaktu(w1, w2);
    printf("Selisih: %d jam %d menit %d detik\n", selisih.jam, selisih.menit, selisih.detik);
    return 0;
}