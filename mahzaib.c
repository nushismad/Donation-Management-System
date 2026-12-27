/* mahzaib.c - Written by: MAHZAIB
   Part: Searching, summary report, and saving/loading the file. */

#include <stdio.h>
#include "project.h"

void searchFamily(struct Family families[], int familyCount)
{
    int id, index;

    printf("Enter Family ID to search: ");
    scanf("%d", &id);

    index = findFamilyIndex(families, familyCount, id);

    if (index == -1) {
        printf("Family not found.\n");
    }
    else {
        printHeader();
        printFamily(families[index]);
    }
}

void showReport(struct Family families[], int familyCount,
                struct Stock stock[])
{
    int i;
    int registered = familyCount;
    int aidGiven = 0;
    int aidPending = 0;

    for (i = 0; i < familyCount; i++) {
        if (families[i].aidReceived == 1) {
            aidGiven++;
        }
        else {
            aidPending++;
        }
    }

    printf("\n========== SUMMARY REPORT ==========\n");
    printf("Total donations recorded : %d\n", donationCount);
    for (i = 0; i < NUM_ITEMS; i++) {
        printf("Total %s donated : %d\n", stock[i].name, itemTotal[i]);
    }
    printf("Total money donated      : Rs %.2f\n", moneyTotal);
    printf("Families registered      : %d\n", familyCount);
    printf("Families given aid       : %d\n", aidGiven);
    printf("Families still waiting   : %d\n", aidPending);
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
