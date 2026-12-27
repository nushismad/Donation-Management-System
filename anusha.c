
/* Written by: ANOUSHA AAMIR (Group Leader)
   Part 1 and 2: Input checking and main initialization. */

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
}
