/* 4. SKU Validation and Display Normalization */
/* Reads into fixed 32-byte buffers, validates one internal hyphen, keeps the original string unchanged, and builds a separate display copy. A blank marker appends nothing. The program rejects input or display strings that exceed the buffer capacity. */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 32

/* Remove the newline added by fgets, if present. */
void removeNewline(char s[]) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\\0';
}

/* Trim leading and trailing whitespace into a separate buffer. */
void trimCopy(const char source[], char dest[]) {
    int start = 0;
    int end = (int)strlen(source) - 1;
    int i, j = 0;

    while (source[start] != '\\0' &&
           isspace((unsigned char)source[start]))
        start++;

    while (end >= start &&
           isspace((unsigned char)source[end]))
        end--;

    for (i = start; i <= end && j < SIZE - 1; i++)
        dest[j++] = source[i];

    dest[j] = '\\0';
}

/* Require exactly one hyphen, with text on both sides. */
int validSKU(const char s[]) {
    int i, hyphens = 0;
    int len = (int)strlen(s);

    if (len == 0)
        return 0;

    for (i = 0; i < len; i++) {
        if (s[i] == '-')
            hyphens++;
    }

    return hyphens == 1 && s[0] != '-' && s[len - 1] != '-';
}

int main(void) {
    char original[SIZE], normalized[SIZE], marker[SIZE];
    char display[SIZE];
    size_t needed;

    printf("Enter SKU (maximum 31 characters): ");
    if (fgets(original, sizeof(original), stdin) == NULL)
        return 1;

    /* Detect a line that did not fit in the input buffer. */
    if (strchr(original, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        printf("Input is too long.\n");
        return 1;
    }

    removeNewline(original);

    /* Identity comparison/validation uses the original input. */
    if (!validSKU(original)) {
        printf("Malformed SKU: exactly one internal hyphen is required.\n");
        return 1;
    }

    trimCopy(original, normalized);

    printf("Enter batch marker (empty for no marker): ");
    if (fgets(marker, sizeof(marker), stdin) == NULL)
        return 1;
    removeNewline(marker);

    /* A blank marker leaves the normalized SKU unchanged. */
    if (marker[0] == '\\0') {
        strcpy(display, normalized);
    } else {
        needed = strlen(normalized) + strlen(marker) + 1;

        if (needed > SIZE) {
            printf("Display would exceed 31 characters.\n");
            return 1;
        }

        strcpy(display, normalized);
        strcat(display, marker);
    }

    printf("\nOriginal SKU: %s\n", original);
    printf("Normalized SKU: %s\n", normalized);
    printf("Display SKU: %s\n", display);

    return 0;
}
