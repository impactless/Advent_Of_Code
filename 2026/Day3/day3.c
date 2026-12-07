#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fin = fopen("../input.txt", "r");

    if (!fin) {
        fprintf(stderr, "no input file\n");
        return 1;
    }

    char map[200][200];
    int len = 0;
    while (fgets(map[len], sizeof(map[0]), fin) != NULL) {
        if (map[len][0] == '#' || map[len][0] == '.')
            len++;
    }

    int result1 = 0;
    int result2 = 0;
    for (int i = 0; i < len; i++)
        for (int j = 0; j < len; j++)
            if (map[i][j] == '#') {
                for (int k = 1; k < len; k++) {
                    if (k + i < len && k + j < len)
                        if (map[i + k][j] == '#' &&
                            map[i][j + k] == '#' && map[i + k][j + k] == '#') {
                            result1++;
                        }

                    for (int t = 0; t < k; t++)
                        if (i + k - t < len && j - t >= 0 && i + t < len && i + k < len && j + k - t < len && j + k - 2 * t >= 0) {
                            if (map[i + k - t][j - t] == '#' &&
                                map[i + t][j + k - t] == '#' && map[i + k][j + k - 2 * t] == '#') {
                                result2++;
                            }
                        }
                }
            }
    
    printf("p1: %d\n", result1);
    printf("p2: %d\n", result2);
    
    fclose(fin);
    return 0;
}