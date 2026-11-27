/* 5. Reusable Stock Update with Pointer Outputs */
/* Uses a function pointer to select the policy. The core function computes into temporary variables and commits both pointer outputs only after validation, so a rejected update is atomic from the caller's perspective. */

#include <stdio.h>

/*
 * A policy returns 1 when accepted and 0 when rejected.
 * Outputs are written only after all checks pass.
 */
typedef int (*Policy)(int stock, int adjustment,
                      int *newStock, int *warningCount);

/* Earlier policy: reject only a negative resulting stock. */
int oldPolicy(int stock, int adjustment,
              int *newStock, int *warningCount) {
    int result = stock + adjustment;

    if (stock < 0 || result < 0)
        return 0;

    *newStock = result;
    *warningCount = (adjustment < 0) ? 1 : 0;
    return 1;
}

/* New policy: also reject adjustments larger than 100. */
int newPolicy(int stock, int adjustment,
              int *newStock, int *warningCount) {
    int result = stock + adjustment;

    if (stock < 0 || result < 0 || adjustment > 100)
        return 0;

    *newStock = result;
    *warningCount = (adjustment < 0) ? 1 : 0;
    return 1;
}

/*
 * Core computation uses a policy supplied by the caller.
 * Temporary variables ensure that rejected calls do not alter
 * either caller output.
 */
int updateStock(int stock, int adjustment,
                int *newStock, int *warningCount,
                Policy policy) {
    int tempStock, tempWarnings;

    if (newStock == NULL || warningCount == NULL || policy == NULL)
        return 0;

    if (!policy(stock, adjustment, &tempStock, &tempWarnings))
        return 0;

    /* Commit both outputs together after successful validation. */
    *newStock = tempStock;
    *warningCount = tempWarnings;
    return 1;
}

int main(void) {
    int stock, adjustment;
    int newStock = 0, warnings = 0;
    int choice, accepted;
    Policy selectedPolicy;

    printf("Enter current stock and adjustment: ");
    scanf("%d%d", &stock, &adjustment);

    printf("Choose policy (1 = old, 2 = new): ");
    scanf("%d", &choice);

    if (choice == 1)
        selectedPolicy = oldPolicy;
    else if (choice == 2)
        selectedPolicy = newPolicy;
    else {
        printf("Invalid policy choice.\n");
        return 1;
    }

    accepted = updateStock(stock, adjustment,
                           &newStock, &warnings, selectedPolicy);

    if (accepted) {
        printf("Update accepted.\n");
        printf("New stock = %d\n", newStock);
        printf("Warning count = %d\n", warnings);
    } else {
        printf("Update rejected. Caller outputs are unchanged.\n");
    }

    return 0;
}
