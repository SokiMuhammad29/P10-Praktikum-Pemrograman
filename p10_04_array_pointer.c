/* Nama file: p10_04_array_pointer.c */
#include <stdio.h>

struct Mahasiswa {
    int nim;
    char nama[40];
    float ipk;
};

int main(void) {
    struct Mahasiswa data[3] = {
        {2001, "Soki", 3.85},
        {2002, "Gumgum", 3.50},
        {2003, "Catur", 3.880}
    };
    struct Mahasiswa *p = data;

    printf("DAFTAR MAHASISWA\n");
    for (int i = 0; i < 3; i++) {
        printf("%d | %s | %.2f\n",
               (p+i)->nim, (p+i)->nama, (p+i)->ipk);
    }
    return 0;
}