/* Combined Relief Aid & Donation Distribution Program */
#include <stdio.h>
#include <string.h>
#define MAX_FAMILIES 100
#define MAX_DONATIONS 200
#define NUM_ITEMS 3
#define LOW_STOCK 20
#define DATA_FILE "data.txt"
struct Family { int id; char name[50]; int size; char area[50]; int urgency; int aidReceived; };
struct Donor { char name[50]; int item; int quantity; float amount; };
struct Stock { char name[30]; int quantity; };

/*Written by: ANOUSHA AAMIR (Group Leader)
   Part: main() function, the menu, and the input-checking functions. */

/* getNumber: reads a whole number and repeats until it is between min and max */
int getNumber(int min, int max)
{
    int n, ok;                                   /* n = the number, ok = did scanf work */
    do {                                         /* keep asking until valid */
        ok = scanf("%d", &n);                    /* read a number (ok is 1 if it worked) */
        if (ok != 1) {                           /* user typed letters, not a number */
            while (getchar() != '\n');           /* throw away the wrong input */
            n = min - 1;                         /* make n invalid so the loop repeats */
        }
        if (n < min || n > max) {                /* number outside allowed range */
            printf("Invalid input. Enter a number from %d to %d: ", min, max);
        }
    } while (n < min || n > max);                /* repeat while invalid */
    return n;                                    /* give the valid number back */
}

/* getAmount: same as getNumber but for money (decimal numbers) */
float getAmount(float min, float max)
{
    float x;                                     /* the amount */
    int ok;                                      /* did scanf work */
    do {                                         /* keep asking until valid */
        ok = scanf("%f", &x);                    /* read a decimal number */
        if (ok != 1) {                           /* wrong input */
            while (getchar() != '\n');           /* throw it away */
            x = min - 1;                         /* make it invalid */
        }
        if (x < min || x > max) {                /* outside range */
            printf("Invalid amount. Enter %.2f to %.2f: ", min, max);
        }
    } while (x < min || x > max);                /* repeat while invalid */
    return x;                                    /* give the valid amount back */
}


/* rabia.c - Written by: RABIA BASHIR JAMRO
   Part: Family records - register, view, update and delete. */
int findFamilyIndex(struct Family families[], int familyCount, int id)
{
    int i;
    for (i = 0; i < familyCount; i++) {
        if (families[i].id == id) return i;
    }
    return -1;
}
void printHeader()
{
    printf("\nID\tName\t\tSize\tArea\t\tUrgency\tAid\n");
    printf("------------------------------------------------------------\n");
}
void printFamily(struct Family *f)
{
    printf("%d\t%s\t\t%d\t%s\t\t", f->id, f->name, f->size, f->area);
    if (f->urgency == 1) printf("Low\t");
    else if (f->urgency == 2) printf("Medium\t");
    else printf("High\t");
    if (f->aidReceived == 1) printf("Received\n");
    else printf("Waiting\n");
}
void registerFamily(struct Family families[], int *familyCount)
{
    int id;
    int n = *familyCount;
    if (n >= MAX_FAMILIES) { printf("Family list is full.\n"); return; }
    printf("Enter family ID (1 to 99999): ");
    id = getNumber(1, 99999);
    if (findFamilyIndex(families, *familyCount, id) != -1) { printf("Error: this family ID already exists.\n"); return; }
    families[n].id = id;
    printf("Enter head of family name (one word): ");
    scanf("%49s", families[n].name);
    printf("Enter number of family members (1 to 30): ");
    families[n].size = getNumber(1, 30);
    printf("Enter area (one word): ");
    scanf("%49s", families[n].area);
    printf("Enter urgency (1=Low, 2=Medium, 3=High): ");
    families[n].urgency = getNumber(1, 3);
    families[n].aidReceived = 0;
    *familyCount = *familyCount + 1;
    printf("Family registered successfully.\n");
}
void viewFamilies(struct Family families[], int familyCount)
{
    int i;
    if (familyCount == 0) { printf("No families registered yet.\n"); return; }
    printHeader();
    for (i = 0; i < familyCount; i++) printFamily(&families[i]);
}
void updateFamily(struct Family families[], int familyCount)
{
    int id, index, choice;
    printf("Enter ID of the family to update: ");
    id = getNumber(1, 99999);
    index = findFamilyIndex(families, familyCount, id);
    if (index == -1) { printf("No family found with this ID.\n"); return; }
    printf("1. Name\n2. Family size\n3. Area\n4. Urgency\n");
    printf("What do you want to change? ");
    choice = getNumber(1, 4);
    switch (choice) {
        case 1: printf("Enter new name: "); scanf("%49s", families[index].name); break;
        case 2: printf("Enter new family size (1 to 30): "); families[index].size = getNumber(1, 30); break;
        case 3: printf("Enter new area: "); scanf("%49s", families[index].area); break;
        case 4: printf("Enter new urgency (1 to 3): "); families[index].urgency = getNumber(1, 3); break;
    }
    printf("Family updated.\n");
}
void deleteFamily(struct Family families[], int *familyCount)
{
    int id, index, i;
    printf("Enter ID of the family to delete: ");
    id = getNumber(1, 99999);
    index = findFamilyIndex(families, *familyCount, id);
    if (index == -1) { printf("No family found with this ID.\n"); return; }
    for (i = index; i < *familyCount - 1; i++) families[i] = families[i + 1];
    *familyCount = *familyCount - 1;
    printf("Family deleted.\n");
}

/* disha.c - Written by: DISHA
   Part: Donations and stock - record donations, show stock, low-stock warnings. */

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

/* areeba.c - Written by: AREEBA
   Part: Selecting pack type and distributing aid to families. */
int getPackType(void)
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
    if (familyCount == 0) { printf("No families are registered yet.\n"); return; }
    printf("Enter family ID: ");
    id = getNumber(1, 99999);
    index = findFamilyIndex(families, familyCount, id);
    if (index == -1) { printf("Family not found.\n"); return; }
    if (families[index].aidReceived == 1) { printf("This family has already received aid.\n"); return; }
    packType = getPackType();
    for (i = 0; i < NUM_ITEMS; i++) if (stock[i].quantity < packContents[packType][i]) enough = 0;
    if (enough == 0) { printf("Not enough stock to distribute this pack.\n"); return; }
    for (i = 0; i < NUM_ITEMS; i++) stock[i].quantity = stock[i].quantity - packContents[packType][i];
    families[index].aidReceived = 1;
    printf("Aid successfully distributed to %s.\n", families[index].name);
}

/* mahzaib.c - Written by: MAHZAIB
   Part: Searching, summary report, and saving/loading the file. */
void searchFamily(struct Family families[], int familyCount)
{
    int id, index;
    printf("Enter Family ID to search: ");
    id = getNumber(1, 99999);
    index = findFamilyIndex(families, familyCount, id);
    if (index == -1) printf("Family not found.\n");
    else { printHeader(); printFamily(&families[index]); }
}
void showReport(struct Family families[], int familyCount,
                struct Donor donations[], int donationCount, struct Stock stock[])
{
    int i, aidGiven = 0, aidPending = 0;
    for (i = 0; i < familyCount; i++) {
        if (families[i].aidReceived == 1) aidGiven++;
        else aidPending++;
    }
    printf("\n========== SUMMARY REPORT ==========\n");
    printf("Total Registered Families: %d\n", familyCount);
    printf("Total Donations Recorded: %d\n", donationCount);
    printf("Families Received Aid: %d\n", aidGiven);
    printf("Families Waiting for Aid: %d\n", aidPending);
    printf("\n========== CURRENT STOCK ==========\n");
    for (i = 0; i < NUM_ITEMS; i++) printf("%s: %d\n", stock[i].name, stock[i].quantity);
}
void saveData(struct Family families[], int familyCount,
              struct Donor donations[], int donationCount, struct Stock stock[])
{
    FILE *fp;
    int i;
    fp = fopen(DATA_FILE, "w");
    if (fp == NULL) { printf("Error saving data.\n"); return; }
    fprintf(fp, "%d\n", familyCount);
    for (i = 0; i < familyCount; i++)
        fprintf(fp, "%d %s %d %s %d %d\n", families[i].id, families[i].name,
                families[i].size, families[i].area, families[i].urgency, families[i].aidReceived);
    fprintf(fp, "%d\n", donationCount);
    for (i = 0; i < donationCount; i++)
        fprintf(fp, "%s %d %d %f\n", donations[i].name, donations[i].item,
                donations[i].quantity, donations[i].amount);
    for (i = 0; i < NUM_ITEMS; i++) fprintf(fp, "%d\n", stock[i].quantity);
    fclose(fp);
    printf("Data saved successfully.\n");
}
void loadData(struct Family families[], int *familyCount,
              struct Donor donations[], int *donationCount, struct Stock stock[])
{
    FILE *fp;
    int i;
    fp = fopen(DATA_FILE, "r");
    if (fp == NULL) { printf("No previous data found. Starting new record.\n"); *familyCount = 0; *donationCount = 0; return; }
    if (fscanf(fp, "%d", familyCount) != 1 || *familyCount < 0 || *familyCount > MAX_FAMILIES) {
        printf("Saved family data is invalid. Starting fresh.\n"); fclose(fp); *familyCount = 0; *donationCount = 0; return;
    }
    for (i = 0; i < *familyCount; i++)
        if (fscanf(fp, "%d %49s %d %49s %d %d", &families[i].id, families[i].name,
                   &families[i].size, families[i].area, &families[i].urgency, &families[i].aidReceived) != 6) break;
    if (i != *familyCount) { printf("Saved family data is incomplete. Starting fresh.\n"); fclose(fp); *familyCount = 0; *donationCount = 0; return; }
    if (fscanf(fp, "%d", donationCount) != 1 || *donationCount < 0 || *donationCount > MAX_DONATIONS) {
        printf("Saved donation data is invalid.\n"); fclose(fp); *donationCount = 0; return;
    }
    for (i = 0; i < *donationCount; i++)
        if (fscanf(fp, "%49s %d %d %f", donations[i].name, &donations[i].item,
                   &donations[i].quantity, &donations[i].amount) != 4) break;
    if (i != *donationCount) { printf("Saved donation data is incomplete.\n"); fclose(fp); *donationCount = 0; return; }
    for (i = 0; i < NUM_ITEMS; i++)
        if (fscanf(fp, "%d", &stock[i].quantity) != 1) break;
    fclose(fp);
    if (i != NUM_ITEMS) { printf("Saved stock data is incomplete.\n"); return; }
    printf("Data loaded successfully.\n");
}

int main()
{
    struct Family families[MAX_FAMILIES];        /* 1D array of families */
    int familyCount = 0;                         /* how many families so far */
    struct Donor donations[MAX_DONATIONS];       /* 1D array of donations */
    int donationCount = 0;                       /* how many donations so far */
    struct Stock stock[NUM_ITEMS];               /* stock of the 3 items */
    int packContents[3][3] = {                   /* 2D array: rows = pack size, columns = item */
        {1, 1, 1},                               /* small pack: 1 food, 1 blanket, 1 medicine */
        {2, 2, 1},                               /* medium pack: 2 food, 2 blankets, 1 medicine */
        {3, 4, 2}                                /* large pack: 3 food, 4 blankets, 2 medicine */
    };
    int choice;                                  /* menu choice */

    initStock(stock);                            /* disha.c: set item names */
    loadData(families, &familyCount, donations, &donationCount, stock); /* mahzaib.c */

    do {                                         /* menu keeps running */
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
        choice = getNumber(0, 10);               /* read a valid choice */

        switch (choice) {                        /* run the chosen function */
            case 1:  addDonation(donations, &donationCount, stock); break;
            case 2:  viewDonations(donations, donationCount, stock); break;
            case 3:  registerFamily(families, &familyCount); break;
            case 4:  viewFamilies(families, familyCount); break;
            case 5:  updateFamily(families, familyCount); break;
            case 6:  deleteFamily(families, &familyCount); break;
            case 7:  searchFamily(families, familyCount); break;
            case 8:  showStock(stock); break;
            case 9:  distributeAid(families, familyCount, stock, packContents); break;
            case 10: showReport(families, familyCount, donations, donationCount, stock); break;
        }
    } while (choice != 0);                       /* stop when the user enters 0 */

    saveData(families, familyCount, donations, donationCount, stock); /* save to file */
    printf("Data saved. Goodbye!\n");
    return 0;
}
