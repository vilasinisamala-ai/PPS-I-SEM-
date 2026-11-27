/* 2. Restocking Orders and Total Cost */
/* Uses the old cost rule before index k and rejects nonpositive-price cost contributions from index k onward. A perishable item with fewer than 2 days left is not reordered; a delay of 3 or more adds 5 units. */

#include <stdio.h>

#define MAX 100

int main(void) {
    int n, k, i;
    int usable, orderQty, orderCount = 0;
    int perishable, daysLeft, delay;
    double price, totalCost = 0.0, cost;

    printf("Enter number of products: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of products.\n");
        return 1;
    }

    printf("Enter policy-change index k (0 to %d): ", n);
    scanf("%d", &k);

    if (k < 0 || k > n) {
        printf("Invalid index k.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        int onHand, reserved;

        printf("\nProduct %d\n", i + 1);
        printf("Enter on-hand, reserved, perishable (1=yes, 0=no), ");
        printf("days left, supplier delay, unit price: ");
        scanf("%d%d%d%d%d%lf", &onHand, &reserved,
              &perishable, &daysLeft, &delay, &price);

        if (onHand < 0 || reserved < 0 ||
            (perishable != 0 && perishable != 1) ||
            daysLeft < 0 || delay < 0) {
            printf("Invalid record; it is rejected.\n");
            continue;
        }

        usable = onHand - reserved;
        orderQty = 0;

        if (usable < 10) {
            /* Perishable goods with less than 2 days are vetoed. */
            if (!(perishable == 1 && daysLeft < 2)) {
                orderQty = 10 - usable;

                if (delay >= 3)
                    orderQty += 5;
            }
        }

        cost = 0.0;

        /*
         * The new price rule starts at index k.
         * Records before k keep the earlier policy.
         */
        if (i >= k && price <= 0) {
            printf("Nonpositive price: cost contribution rejected.\n");
        } else {
            cost = orderQty * price;
        }

        if (orderQty > 0)
            orderCount++;

        totalCost += cost;

        printf("Usable stock = %d, order quantity = %d\n",
               usable, orderQty);
        printf("Cost contribution = %.2f\n", cost);
    }

    printf("\nNumber of products ordered = %d\n", orderCount);
    printf("Total cost = %.2f\n", totalCost);

    return 0;
}
