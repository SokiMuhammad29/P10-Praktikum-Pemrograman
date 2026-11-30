#include <stdio.h>

int sama_str(char s1[], char s2[]) {
    int i = 0;

    while (s1[i] == s2[i] && s1[i] != '\0' && s2[i] != '\0') {
        ++i;
    }
    if (s1[i] == '\0' && s2[i] == '\0')
        return 1;
    return 0;
}

int main(void) {
    char kata1[30], kata2[30];

    printf("Masukkan kata pertama : ");
    if (scanf("%29s", kata1) != 1) return 1;
    printf("Masukkan kata kedua   : ");
    if (scanf("%29s", kata2) != 1) return 1;

    if (sama_str(kata1, kata2))
        printf("Kedua kata sama.\n");
    else
        printf("Kedua kata berbeda.\n");
    return 0;
}