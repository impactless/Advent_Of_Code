#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int strcompare(char a[], char b[], int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != '?')
            if (a[i] != b[i])
                return 1;

    return 0;
}

int minInt(int a, int b) {
    return a < b ? a : b;
}

int check(char a[], char b[], int n, int len) {
    int k = 0;

    char c[strlen(b)];
    strcpy(c, b);

    for (int i = 0; i < len && k == 0; i += n) {
        for (int j = 0; j < minInt(n, len - i); j++)
            if (c[j] == '?' && a[j + i] != '?')
                c[j] = a[j + i];

        k += strcompare(a + i, c, minInt(n, len - i));
    }

    return k;
}

int find(char a[]) {
    char b[strlen(a)];
    for (int i = 0; i < strlen(a); i++)
        b[i] = 0;

    int k = 0;
    int ok = 1;
    for (int i = 0; i < strlen(a) && a[i] != '\n' && a[i] != '\0' && ok; i++) {
        k++;

        b[i] = a[i];

        if (check(a, b, k, strlen(a) - 1) == 0)
            ok = 0;
    }

    return k;
}

int main() {
    FILE *fin = fopen("../input.txt", "r");

    if (!fin) {
        fprintf(stderr, "no input file\n");
        return 1;
    }

    int result1 = 0;
    int result2 = 0;
    
    char barcode[15];
    char Barcode[24005];
    int Len = 0;
    
    while (fgets(barcode, 15, fin) != NULL) {
        for (int i = 0; i < strlen(barcode); i++)
            if (barcode[i] != '\n')
                Barcode[Len++] = barcode[i];

        result1 += find(barcode);
    }
    
    result2 = find(Barcode);
    
    printf("p1: %d\n", result1);
    printf("p2: %d\n", result2);
    
    fclose(fin);
    return 0;
}