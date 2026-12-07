#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fin = fopen("../input.txt", "r");

    if (!fin) {
        fprintf(stderr, "no input file\n");
        return 1;
    }

    int id;
    int freq[1001] = {0};

    while (fscanf(fin, "%d", &id) != EOF) {
        freq[id]++;
    }

    int ids[1001];
    for (int i = 0; i < 1000; i++)
        ids[i] = i;

    int tmp;
    for (int i = 0; i < 1000; i++)
        for (int j = i + 1; j < 1000; j++)
            if (freq[i] < freq[j]) {
                tmp = freq[i];
                freq[i] = freq[j];
                freq[j] = tmp;

                tmp = ids[i];
                ids[i] = ids[j];
                ids[j] = tmp;
            }
    
    int result1 = 1;
    for (int i = 0; i < 3; i++)
        result1 *= ids[i];
    
    int result2 = 1;
    for (int i = 999, k = 0; i >= 0 && k < 3; i--)
        if (freq[i] != 0) {
            result2 *= ids[i];
            k++;
        }
    
    printf("p1: %d\n", result1);
    printf("p2: %d\n", result2);
    
    fclose(fin);
    return 0;
}