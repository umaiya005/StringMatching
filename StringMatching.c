#include <stdio.h>
#include <string.h>

#define MAX 100005

void computeLPS(char pattern[], int m, int lps[]) {
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void KMP(char sequence[], char pattern[], int circular) {
    int n = strlen(sequence);
    int m = strlen(pattern);

    int lps[MAX];

    computeLPS(pattern, m, lps);

    int i = 0;
    int j = 0;
    int count = 0;

    int limit = circular ? n + m - 1 : n;

    if (circular)
        printf("Circular Matching: ");
    else
        printf("Linear Matching: ");

    while (i < limit) {
        char current;

        if (circular)
            current = sequence[i % n];
        else
            current = sequence[i];

        if (current == pattern[j]) {
            i++;
            j++;

            if (j == m) {
                int start = i - m;

                if (!circular || start < n) {
                    if (count > 0)
                        printf(" ");

                    printf("%d", start);
                    count++;
                }

                j = lps[j - 1];
            }
        } else {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    if (count == 0)
        printf("Not Found");

    printf("\n");
}

int main() {
    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("File not found!\n");
        return 1;
    }

    char sequence[MAX];
    char pattern[MAX];

    if (fscanf(file, "%100004s %100004s",
               sequence, pattern) != 2) {
        printf("Invalid input!\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    int n = strlen(sequence);
    int m = strlen(pattern);

    if (n == 0 || m == 0 || m > n) {
        printf("Linear Matching: Not Found\n");
        printf("Circular Matching: Not Found\n");
        return 0;
    }

    KMP(sequence, pattern, 0);
    KMP(sequence, pattern, 1);

    return 0;
}
