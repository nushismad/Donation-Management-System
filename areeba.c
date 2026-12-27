#include <stdio.h>
#include "project.h"

int getPackType()
{
    int choice;

    printf("\nSelect pack type:\n");
    printf("1. Small Pack\n");
    printf("2. Medium Pack\n");
    printf("3. Large Pack\n");
    printf("Enter your choice: ");

    choice = getNumber(1, 3);

    return choice - 1;
}
void distributeAid(struct Family families[], int familyCount,
                   struct Stock stock[], int packContents[3][3])
{
    int id, index, packType;
    int i, enough = 1;

    if (familyCount == 0) {
        printf("No families are registered yet.\n");
        return;
    }

    printf("Enter family ID: ");
    id = getNumber(1, 99999);

    index = findFamilyIndex(families, familyCount, id);

    if (index == -1) {
        printf("Family not found.\n");
        return;
    }

    if (families[index].aidReceived == 1) {
        printf("This family has already received aid.\n");
        return;
    }