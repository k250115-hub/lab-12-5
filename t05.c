#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int getType(char c) {
    if (isupper(c)) return 1;
    if (islower(c)) return 2;
    if (isdigit(c)) return 3;
    return 4;
}

int main() {
    int n, i, j;
    char *pattern;
    char **passwords;
    char buffer[200];

    int maxIndex = 0;
    float maxScore = 0;

    printf("Enter number of participants: ");
    scanf("%d", &n);
    getchar();

    pattern = (char *)malloc(200 * sizeof(char));

    printf("Enter password pattern: ");
    fgets(pattern, 200, stdin);

    int len = strlen(pattern);
    if (pattern[len - 1] == '\n') {
        pattern[len - 1] = '\0';
        len--;
    }

    passwords = (char **)malloc(n * sizeof(char *));

    for (i = 0; i < n; i++) {
        printf("Enter password attempt %d: ", i + 1);
        fgets(buffer, sizeof(buffer), stdin);

        int l = strlen(buffer);
        if (buffer[l - 1] == '\n') {
            buffer[l - 1] = '\0';
            l--;
        }

        passwords[i] = (char *)malloc((l + 1) * sizeof(char));

        strcpy(passwords[i], buffer);
    }

    printf("\nSimilarity Results:\n");

    for (i = 0; i < n; i++) {
        int match = 0;
        int minLen = strlen(passwords[i]) < len ? strlen(passwords[i]) : len;

        for (j = 0; j < minLen; j++) {
            if (getType(passwords[i][j]) == getType(pattern[j])) {
                match++;
            }
        }

        float score = ((float)match / len) * 100;

        printf("%s -> %.2f%%\n", passwords[i], score);

        if (score > maxScore) {
            maxScore = score;
            maxIndex = i;
        }
    }

    printf("\nHighest similarity password: %s (%.2f%%)\n", passwords[maxIndex], maxScore);

    free(pattern);

    for (i = 0; i < n; i++) {
        free(passwords[i]);
    }

    free(passwords);

    return 0;
}