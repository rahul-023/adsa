#include <stdio.h>
#include <string.h>

// Function to compute LPS (Longest Prefix Suffix) array
void computeLPSArray(char pattern[], int M, int lps[]) {
    int len = 0; // length of the previous longest prefix suffix
    lps[0] = 0;  // LPS of first character is always 0

    int i = 1;
    while (i < M) {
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

// Function to perform KMP search
void KMPSearch(char pattern[], char text[]) {
    int M = strlen(pattern);
    int N = strlen(text);

    // Remove newline if present
    if (text[N - 1] == '\n')
        text[N - 1] = '\0';
    if (pattern[M - 1] == '\n')
        pattern[M - 1] = '\0';

    M = strlen(pattern);
    N = strlen(text);

    int lps[M];
    computeLPSArray(pattern, M, lps);

    int i = 0; // index for text[]
    int j = 0; // index for pattern[]
    int found = 0;

    while (i < N) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }

        if (j == M) {
            printf("Pattern found at index %d\n", i - j);
            j = lps[j - 1];
            found = 1;
        } else if (i < N && pattern[j] != text[i]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    if (!found)
        printf("Pattern not found in the text.\n");
}

int main() {
    char text[100], pattern[50];

    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);

    printf("Enter the pattern to search: ");
    fgets(pattern, sizeof(pattern), stdin);

    printf("\n--- KMP String Matching ---\n");
    KMPSearch(pattern, text);

    return 0;
}
