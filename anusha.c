
/* Written by: ANOUSHA AAMIR (Group Leader)
   Part 1, 2 and 3: Input checking, main function and menu. */

#include <stdio.h>
#include "project.h"

int getNumber(int min, int max)
{
    int n, ok;
    do {
        ok = scanf("%d", &n);
        if (ok != 1) {
            while (getchar() != '\n');
            n = min - 1;
        }
        if (n < min || n > max) {
            printf("Invalid input. Enter a number from %d to %d: ", min, max);
        }
    } while (n < min || n > max);
    return n;
}

float getAmount(float min, float max)
{
    float x;
    int ok;
    do {
        ok = scanf("%f", &x);
        if (ok != 1) {
            while (getchar() != '\n');
            x = min - 1;
        }
        if (x < min || x > max) {
            printf("Invalid amount. Enter %.2f to %.2f: ", min, max);
        }
    } while (x < min || x > max);
    return x;
}

int main()
{
    struct Family families[MAX_FAMILIES];
    int familyCount = 0;

    struct Donor donations[MAX_DONATIONS];
    int donationCount = 0;

    struct Stock stock[NUM_ITEMS];

    int packContents[3][3] = {
        {1, 1, 1},
        {2, 2, 1},
        {3, 4, 2}
    };

    int choice;

    initStock(stock);
    loadData(families, &familyCount, donations, &donationCount, stock);

    do {
        printf("\n===== RELIEF AID & DONATION DISTRIBUTION =====\n");
        printf(" 1. Record a donation\n");
        printf(" 2. View all donations\n");
        printf(" 3. Register a family\n");
        printf(" 4. View all families\n");
        printf(" 5. Update a family\n");
        printf(" 6. Delete a family\n");
        printf(" 7. Search for a family\n");
        printf(" 8. Show stock\n");
        printf(" 9. Distribute aid to a family\n");
        printf("10. Summary report\n");
        printf(" 0. Save and exit\n");

        printf("Enter your choice: ");
        choice = getNumber(0, 10);

        switch (choice) {
            case 1: addDonation(donations, &donationCount, stock); break;
            case 2: viewDonations(donations, donationCount, stock); break;
            case 3: registerFamily(families, &familyCount); break;
            case 4: viewFamilies(families, familyCount); break;
            case 5: updateFamily(families, familyCount); break;
            case 6: deleteFamily(families, &familyCount); break;
            case 7: searchFamily(families, familyCount); break;
            case 8: showStock(stock); break;
            case 9: distributeAid(families, familyCount, stock, packContents); break;
            case 10: showReport(families, familyCount, donations, donationCount, stock); break;
        }

    } while (choice != 0);

    saveData(families, familyCount, donations, donationCount, stock);

    printf("Data saved. Goodbye!\n");

    return 0;
}
