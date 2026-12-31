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
    printf("Total Registered Families: %d\n", registered);
    printf("Families Received Aid: %d\n", aidGiven);
    printf("Families Waiting for Aid: %d\n", aidPending);

  printf("\n========== CURRENT STOCK ==========\n");

    for (i = 0; i < NUM_ITEMS; i++) {
        printf("%s: %d\n", stock[i].itemName, stock[i].quantity);
    }
}

void saveData(struct Family families[], int familyCount,
              struct Stock stock[])
{
    FILE *fp;
    int i;

    fp = fopen(DATA_FILE, "w");

    if (fp == NULL) {
        printf("Error saving data.\n");
        return;
    }

    fprintf(fp, "%d\n", familyCount);

    for (i = 0; i < familyCount; i++) {
        fprintf(fp, "%d %s %s %d %d\n",
                families[i].id,
                families[i].name,
                families[i].address,
                families[i].familySize,
                families[i].aidReceived);
    }

    for (i = 0; i < NUM_ITEMS; i++) {
        fprintf(fp, "%s %d\n",
                stock[i].itemName,
                stock[i].quantity);
    }

    fclose(fp);

    printf("Data saved successfully.\n");
}

void loadData(struct Family families[], int *familyCount,
              struct Stock stock[])
{
    FILE *fp;
    int i;

    fp = fopen(DATA_FILE, "r");

    if (fp == NULL) {
        printf("No previous data found. Starting new record.\n");
        *familyCount = 0;
        return;
    }

    fscanf(fp, "%d", familyCount);

    for (i = 0; i < *familyCount; i++) {
        fscanf(fp, "%d %s %s %d %d",
               &families[i].id,
               families[i].name,
               families[i].address,
               &families[i].familySize,
               &families[i].aidReceived);
    }

    for (i = 0; i < NUM_ITEMS; i++) {
        fscanf(fp, "%s %d",
               stock[i].itemName,
               &stock[i].quantity);
    }

    fclose(fp);

    printf("Data loaded successfully.\n");