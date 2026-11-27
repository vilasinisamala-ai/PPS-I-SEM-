/* 3. First Three Products by Usable Stock */
/* Ranks only valid records, from smallest to largest usable stock. Equal values are ordered by original input position. An index array is sorted, so product codes and quantities remain aligned and unselected records are preserved. */

#include <stdio.h>

#define MAX 40

int main(void) {
    int n, i, j, temp;
    int code[MAX], onHand[MAX], reserved[MAX];
    int usable[MAX], order[MAX], validCount = 0;

    printf("Enter number of products (maximum 40): ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of products.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter product code, on-hand and reserved: ");
        scanf("%d%d%d", &code[i], &onHand[i], &reserved[i]);

        if (onHand[i] >= 0 && reserved[i] >= 0) {
            usable[i] = onHand[i] - reserved[i];
            order[validCount++] = i;
        } else {
            usable[i] = 0; /* Excluded from ranking. */
        }
    }

    /*
     * Stable selection by comparing usable stock, then original
     * index. The product arrays themselves are never rearranged.
     */
    for (i = 0; i < validCount - 1; i++) {
        int best = i;

        for (j = i + 1; j < validCount; j++) {
            if (usable[order[j]] < usable[order[best]] ||
                (usable[order[j]] == usable[order[best]] &&
                 order[j] < order[best])) {
                best = j;
            }
        }

        temp = order[i];
        order[i] = order[best];
        order[best] = temp;
    }

    printf("\nFirst three eligible ranks (ascending):\n");
    if (validCount == 0) {
        printf("No eligible products.\n");
    } else {
        int limit = validCount < 3 ? validCount : 3;

        for (i = 0; i < limit; i++) {
            int p = order[i];
            printf("Rank %d: code=%d, usable stock=%d, original position=%d\n",
                   i + 1, code[p], usable[p], p + 1);
        }
    }

    printf("\nAll original records (unchanged order):\n");
    for (i = 0; i < n; i++) {
        printf("Position %d: code=%d, on-hand=%d, reserved=%d",
               i + 1, code[i], onHand[i], reserved[i]);
        if (onHand[i] >= 0 && reserved[i] >= 0)
            printf(", usable=%d\n", usable[i]);
        else
            printf(", INVALID / excluded\n");
    }

    return 0;
}
