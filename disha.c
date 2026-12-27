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