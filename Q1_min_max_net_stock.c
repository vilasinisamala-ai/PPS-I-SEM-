/* 1. Minimum and Maximum Net Stock */
/* Rejects records with negative on-hand or reserved quantities. It reports both extremes and their original 1-based positions. If all records are invalid, it prints the required explicit message. */

#include <stdio.h>

#define MAX 100

int main(void) {
    int n, i, onHand[MAX], reserved[MAX];
    int net, minNet, maxNet, minPos, maxPos;
    int validCount = 0;

    printf("Enter number of products: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of products.\n");
        return 1;
    }

    /* Keep the original input order for the audit. */
    for (i = 0; i < n; i++) {
        printf("Product %d - on-hand and reserved: ", i + 1);
        scanf("%d%d", &onHand[i], &reserved[i]);
    }

    for (i = 0; i < n; i++) {
        /* Negative quantities make a record invalid. */
        if (onHand[i] < 0 || reserved[i] < 0)
            continue;

        net = onHand[i] - reserved[i];

        /* Strict comparisons preserve the first position on ties. */
        if (validCount == 0) {
            minNet = maxNet = net;
            minPos = maxPos = i;
        } else {
            if (net < minNet) {
                minNet = net;
                minPos = i;
            }
            if (net > maxNet) {
                maxNet = net;
                maxPos = i;
            }
        }
        validCount++;
    }

    if (validCount == 0) {
        printf("No product has valid net stock.\n");
    } else {
        printf("Lowest net stock = %d at position %d\n",
               minNet, minPos + 1);
        printf("Highest net stock = %d at position %d\n",
               maxNet, maxPos + 1);
        printf("Valid products = %d\n", validCount);
    }

    printf("\nOriginal records (audit order):\n");
    for (i = 0; i < n; i++)
        printf("Position %d: on-hand=%d, reserved=%d\n",
               i + 1, onHand[i], reserved[i]);

    return 0;
}
