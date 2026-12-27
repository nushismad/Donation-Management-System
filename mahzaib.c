/* mahzaib.c - Written by: MAHZAIB
   Part: Searching, summary report, and saving/loading the file. */
#include <stdio.h>               /* for printf, scanf, file functions */
#include <string.h>              /* for strcmp */
#include "project.h"             /* shared structures and functions */

/* searchFamily: search by ID, name or area */
void searchFamily(struct Family families[], int familyCount)
{
    int choice, id, i, index;                    /* menu choice, ID, loop counter, position */
    int found = 0;                               /* how many families matched */
    char text[50];                               /* name or area typed by the user */

    printf("1. Search by ID\n2. Search by name\n3. Search by area\n");
    printf("Enter your choice: ");
        choice = getNumber(1, 3);

    if (choice == 1) {                           /* search by ID */
        printf("Enter family ID: ");
        id = getNumber(1, 99999);
        index = findFamilyIndex(families, familyCount, id);
        if (index != -1) {                       /* found */
            printHeader();
            printFamily(&families[index]);
            found = 1;
        }
    } else {                                     /* search by name or area */
        printf("Enter text to search (same spelling as saved): ");
        scanf("%s", text);
        for (i = 0; i < familyCount; i++) {      /* check every family */
            if (choice == 2 && strcmp(families[i].name, text) == 0) { /* name matches */
                if (found == 0) printHeader();
                printFamily(&families[i]);
                found++;
            } else if (choice == 3 && strcmp(families[i].area, text) == 0) { /* area matches */
                if (found == 0) printHeader();
                printFamily(&families[i]);
                found++;
            }
        }
    }

    if (found == 0) {                            /* nothing matched */
        printf("No matching family found.\n");
    }
}
/* showReport: summary of donations, aid given and families waiting */
void showReport(struct Family families[], int familyCount,
                struct Donor donations[], int donationCount, struct Stock stock[])
{
    int i;                                       /* loop counter */
    int helped = 0, waiting = 0;                 /* families helped / still waiting */
    int itemTotal[NUM_ITEMS] = {0, 0, 0};        /* total donated for each item */
    float moneyTotal = 0;                        /* total money donated */

    for (i = 0; i < donationCount; i++) {        /* add up donations */
        if (donations[i].item >= 0) {            /* item donation */
            itemTotal[donations[i].item] = itemTotal[donations[i].item] + donations[i].quantity;
        } else {                                 /* money donation */
            moneyTotal = moneyTotal + donations[i].amount;
        }
    }
    for (i = 0; i < familyCount; i++) {          /* count helped and waiting */
        if (families[i].aidReceived == 1) {
            helped++;
        } else {
            waiting++;
        }
    }

    printf("\n========== SUMMARY REPORT ==========\n");
    printf("Total donations recorded : %d\n", donationCount);
    for (i = 0; i < NUM_ITEMS; i++) {
        printf("Total %s donated : %d\n", stock[i].name, itemTotal[i]);
    }
    printf("Total money donated      : Rs %.2f\n", moneyTotal);
    printf("Families registered      : %d\n", familyCount);
    printf("Families given aid       : %d\n", helped);
    printf("Families still waiting   : %d\n", waiting);
    printf("Items running low        : %d\n", countLowStock(stock));

    showStock(stock);                            /* current stock (disha.c) */

    if (waiting > 0) {                           /* list the waiting families */
        printf("\nFamilies still waiting for aid:");
        printHeader();
        for (i = 0; i < familyCount; i++) {
            if (families[i].aidReceived == 0) {
                printFamily(&families[i]);
            }
        }
    }
}
/* saveData: writes everything to the file */
void saveData(struct Family families[], int familyCount,
              struct Donor donations[], int donationCount, struct Stock stock[])
{
    FILE *fp;                                    /* file pointer */
    int i;                                       /* loop counter */

    fp = fopen(DATA_FILE, "w");                  /* open file for writing */
    if (fp == NULL) {                            /* could not open */
        printf("Error: could not save data.\n");
        return;
    }
    fprintf(fp, "%d\n", familyCount);            /* number of families */
    for (i = 0; i < familyCount; i++) {          /* write each family */
        fprintf(fp, "%d %s %d %s %d %d\n", families[i].id, families[i].name,
                families[i].size, families[i].area, families[i].urgency,
                families[i].aidReceived);
    }
    fprintf(fp, "%d\n", donationCount);          /* number of donations */
    for (i = 0; i < donationCount; i++) {        /* write each donation */
        fprintf(fp, "%s %d %d %f\n", donations[i].name, donations[i].item,
                donations[i].quantity, donations[i].amount);
    }
    for (i = 0; i < NUM_ITEMS; i++) {            /* write stock quantities */
        fprintf(fp, "%d\n", stock[i].quantity);
    }
    fclose(fp);                                  /* close the file */
}

/* loadData: reads saved records from the file (if it exists) */
void loadData(struct Family families[], int *familyCount,
              struct Donor donations[], int *donationCount, struct Stock stock[])
{
    FILE *fp;                                    /* file pointer */
    int i;                                       /* loop counter */

    fp = fopen(DATA_FILE, "r");                  /* open file for reading */
    if (fp == NULL) {                            /* no file yet (first run) */
        printf("No saved data found. Starting fresh.\n");
        return;
    }
    fscanf(fp, "%d", familyCount);               /* read number of families */
    for (i = 0; i < *familyCount; i++) {         /* read each family */
        fscanf(fp, "%d %s %d %s %d %d", &families[i].id, families[i].name,
               &families[i].size, families[i].area, &families[i].urgency,
               &families[i].aidReceived);
    }
    fscanf(fp, "%d", donationCount);             /* read number of donations */
    for (i = 0; i < *donationCount; i++) {       /* read each donation */
        fscanf(fp, "%s %d %d %f", donations[i].name, &donations[i].item,
               &donations[i].quantity, &donations[i].amount);
    }
    for (i = 0; i < NUM_ITEMS; i++) {            /* read stock quantities */
        fscanf(fp, "%d", &stock[i].quantity);
    }
    fclose(fp);                                  /* close the file */
    printf("Saved data loaded.\n");
}
