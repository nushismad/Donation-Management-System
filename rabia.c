/* rabia.c - Written by: RABIA BASHIR JAMRO
   Part: Family records - register, view, update and delete. */
#include <stdio.h>               /* for printf and scanf */
#include "project.h"             /* shared structures and functions */

/* findFamilyIndex: looks for a family ID in the array.
   Returns its position, or -1 if not found. */
int findFamilyIndex(struct Family families[], int familyCount, int id)
{
    int i;                                       /* loop counter */
    for (i = 0; i < familyCount; i++) {          /* check every family */
        if (families[i].id == id) {              /* ID matches */
            return i;                            /* return its position */
        }
    }
    return -1;                                   /* not found */
}

/* printHeader: prints the table heading */
void printHeader()
{
    printf("\nID\tName\t\tSize\tArea\t\tUrgency\tAid\n");
    printf("------------------------------------------------------------\n");
}

/* printFamily: prints one family. f is a pointer to the family structure. */
void printFamily(struct Family *f)
{
    printf("%d\t%s\t\t%d\t%s\t\t", f->id, f->name, f->size, f->area);
    if (f->urgency == 1) {                       /* show urgency as a word */
        printf("Low\t");
    } else if (f->urgency == 2) {
        printf("Medium\t");
    } else {
        printf("High\t");
    }
    if (f->aidReceived == 1) {                   /* show aid status */
        printf("Received\n");
    } else {
        printf("Waiting\n");
    }
}
/* registerFamily: adds a new family. familyCount is a pointer so we can change it. */
void registerFamily(struct Family families[], int *familyCount)
{
    int id;                                      /* ID typed by the user */
    int n = *familyCount;                        /* position of the new family */

    if (n >= MAX_FAMILIES) {                     /* array is full */
        printf("Family list is full.\n");
        return;
    }

    printf("Enter family ID (1 to 99999): ");
    id = getNumber(1, 99999);                    /* read a valid ID */
    if (findFamilyIndex(families, *familyCount, id) != -1) { /* duplicate ID check */
        printf("Error: this family ID already exists.\n");
        return;
    }

    families[n].id = id;                         /* save the ID */
    printf("Enter head of family name (one word): ");
    scanf("%s", families[n].name);               /* read the name */
    printf("Enter number of family members (1 to 30): ");
    families[n].size = getNumber(1, 30);         /* read the size */
    printf("Enter area (one word): ");
    scanf("%s", families[n].area);               /* read the area */
    printf("Enter urgency (1=Low, 2=Medium, 3=High): ");
    families[n].urgency = getNumber(1, 3);       /* read the urgency */
    families[n].aidReceived = 0;                 /* no aid received yet */

    *familyCount = *familyCount + 1;             /* one more family */
    printf("Family registered successfully.\n");
}

/* viewFamilies: shows all families */
void viewFamilies(struct Family families[], int familyCount)
{
    int i;                                       /* loop counter */
    if (familyCount == 0) {                      /* nothing to show */
        printf("No families registered yet.\n");
        return;
    }
    printHeader();                               /* print the heading */
    for (i = 0; i < familyCount; i++) {          /* go through all families */
        printFamily(&families[i]);               /* print each one */
    }
}