#include <stdio.h>
#include <stdlib.h>

char waypoints[48] = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
int dist[6][48];
char map[6] = "roygbv";

int main() {
    FILE *fin = fopen("../input.txt", "r");

    if (!fin) {
        fprintf(stderr, "no input file\n");
        return 1;
    }

    // red (r), orange (o), yellow (y), green (g), blue (b), and violet (v)

    char program[4096];
    int freq[6] = {0};
    int len = 0;

    if (fgets(program, sizeof(program), fin)) {
        for (len = 0; len < sizeof(program) && program[len] != '\n'; len++) {
            switch (program[len]) {
                case 'r':   freq[0]++;  continue;
                case 'o':   freq[1]++;  continue;
                case 'y':   freq[2]++;  continue;
                case 'g':   freq[3]++;  continue;
                case 'b':   freq[4]++;  continue;
                case 'v':   freq[5]++;  continue;
                default: break;
            }
        }
        
        if (len == sizeof(program)) {
            fprintf(stderr, "input overflow\n");
            return 2;
        }
    } else {
        fprintf(stderr, "no input\n");
        return 3;
    }
    
    int pos = -1;
    for (int i = 0; i < 48; i++)
        if (pos == -1 && waypoints[i] == 'r')
           pos = i;
    int start_pos = pos;

    int result1 = 0;
    for (int k = 0; k < len; k++) {
        do  {
            pos++;
            pos %= 48;
            result1++;
        } while ((waypoints[pos] != program[k]));
    }

    for (int i = 0; i < 48; i++) {
        int ok = 6;
        for (int j = 1; j < 49 && ok; j++)
            for (int k = 0; k < 6; k++)
                if (waypoints[(i + j) % 48] == map[k] && dist[k][i] == 0) {
                    dist[k][i] = j;
                    ok--;
                }
    }

    int result2 = 0;

    int k = 0;
    for (int i = 0; i < 6; i++)
        k += freq[i];

    pos = start_pos;
    while (k > 0) {
        int best = 0;
        int j = -1;
        for (int i = 0; i < 6; i++)
            if (freq[i] > 0)
                if (waypoints[(pos + dist[i][pos]) % 48] == map[i])
                    if (best < dist[i][pos]) {
                        j = i;
                        best = dist[i][pos];
                    }

        k--;
        freq[j]--;
        result2 += best;
        pos = (pos + best) % 48;
    }
    
    printf("p1: %d\n", result1);
    printf("p2: %d\n", result2);
    
    fclose(fin);
    return 0;
}