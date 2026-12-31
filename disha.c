/* disha.c - Written by: DISHA
   Part: Donations and stock - record donations, show stock, low-stock warnings. */
#include <stdio.h>               /* for printf and scanf */
#include <string.h>              /* for strcpy */
#include "project.h"             /* shared structures and functions */

/* initStock: gives names to the 3 items and sets stock to 0 */
void initStock(struct Stock stock[])
{
    char names[NUM_ITEMS][30] = {"Food_Packs", "Blankets", "Medicine_Kits"}; /* 2D array of names */
    int i;                                       /* loop counter */
    for (i = 0; i < NUM_ITEMS; i++) {
        strcpy(stock[i].name, names[i]);         /* copy the name into the structure */
        stock[i].quantity = 0;                   /* start with zero stock */
    }
}
/* addDonation: records a donation and adds it to the stock */
void addDonation(struct Donor donations[], int *donationCount, struct Stock stock[])
{
    int n = *donationCount;                      /* position of the new donation */
    int type, i;                                 /* menu choice, loop counter */

    if (n >= MAX_DONATIONS) {                    /* array is full */
        printf("Donation list is full.\n");
        return;
    }

    printf("Enter donor name (one word): ");
    scanf("%s", donations[n].name);              /* read the donor name */

    printf("What is being donated?\n");
    for (i = 0; i < NUM_ITEMS; i++) {            /* show the item list */
        printf(" %d. %s\n", i + 1, stock[i].name);
    }
    printf(" 4. Money\n");
    printf("Enter your choice: ");
    type = getNumber(1, 4);

    if (type <= 3) {                             /* an item was chosen */
        donations[n].item = type - 1;            /* save item number (0 to 2) */
        printf("Enter quantity (1 to 100000): ");
        donations[n].quantity = getNumber(1, 100000); /* no negative quantity allowed */
        donations[n].amount = 0;                 /* no money */
        stock[type - 1].quantity = stock[type - 1].quantity + donations[n].quantity; /* add to stock */
    } else {                                     /* money was chosen */
        donations[n].item = -1;                  /* -1 means money */
        donations[n].quantity = 0;               /* no items */
        printf("Enter amount in Rs: ");
        donations[n].amount = getAmount(1, 100000000); /* no negative money allowed */
    }

    *donationCount = *donationCount + 1;         /* one more donation */
    printf("Donation recorded. Thank you!\n");
}
/* viewDonations: shows all donations */
void viewDonations(struct Donor donations[], int donationCount, struct Stock stock[])
{
    int i;                                       /* loop counter */
    if (donationCount == 0) {                    /* nothing to show */
        printf("No donations recorded yet.\n");
        return;
    }
    printf("\nNo.\tDonor\t\tDonation\n");
    printf("------------------------------------\n");
    for (i = 0; i < donationCount; i++) {        /* go through all donations */
        printf("%d\t%s\t\t", i + 1, donations[i].name);
        if (donations[i].item >= 0) {            /* an item donation */
            printf("%d x %s\n", donations[i].quantity, stock[donations[i].item].name);
        } else {                                 /* a money donation */
            printf("Rs %.2f\n", donations[i].amount);
        }
    }
}

/* showStock: shows the stock with warnings for low items */
void showStock(struct Stock stock[])
{
    int i;                                       /* loop counter */
    printf("\nItem\t\t\tIn Stock\tStatus\n");
    printf("--------------------------------------------\n");
    for (i = 0; i < NUM_ITEMS; i++) {            /* go through all items */
        printf("%s\t\t%d\t\t", stock[i].name, stock[i].quantity);
        if (stock[i].quantity == 0) {            /* nothing left */
            printf("OUT OF STOCK!\n");
        } else if (stock[i].quantity < LOW_STOCK) { /* running low */
            printf("WARNING: running low\n");
        } else {                                 /* enough */
            printf("OK\n");
        }
    }
}

/* countLowStock: returns how many items are running low */
int countLowStock(struct Stock stock[])
{
    int i, count = 0;                            /* loop counter, total */
    for (i = 0; i < NUM_ITEMS; i++) {
        if (stock[i].quantity < LOW_STOCK) {     /* this item is low */
            count++;                             /* add 1 to the count */
        }
    }
    return count;                                /* give the total back */
}
