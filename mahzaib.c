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