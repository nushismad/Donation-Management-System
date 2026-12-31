/* project.h - shared header used by all five files.
   It holds the structures and the list of functions, so the files can
   work together as one program. */

#define MAX_FAMILIES  100        /* most families we can store */
#define MAX_DONATIONS 200        /* most donations we can store */
#define NUM_ITEMS     3          /* food packs, blankets, medicine kits */
#define LOW_STOCK     20         /* below this, show a low-stock warning */
#define DATA_FILE "data.txt"     /* file where records are saved */

/* Structure for one family */
struct Family {
    int id;                      /* family ID */
    char name[50];               /* name of head of family (one word) */
    int size;                    /* number of members */
    char area[50];               /* area (one word) */
    int urgency;                 /* 1 = low, 2 = medium, 3 = high */
    int aidReceived;             /* 0 = waiting, 1 = received aid */
};

/* Structure for one donation */
struct Donor {
    char name[50];               /* donor name (one word) */
    int item;                    /* item number 0 to 2, or -1 for money */
    int quantity;                /* units donated (0 for money) */
    float amount;                /* money donated (0 for items) */
};

/* Structure for one stock item */
struct Stock {
    char name[30];               /* item name */
    int quantity;                /* units in stock */
};

/* ----- anousha.c ----- */
int getNumber(int min, int max);                 /* read a whole number in range */
float getAmount(float min, float max);           /* read a money amount in range */

/* ----- rabia.c ----- */
int findFamilyIndex(struct Family families[], int familyCount, int id);
void printHeader();                              /* heading for family table */
void printFamily(struct Family *f);              /* print one family */
void registerFamily(struct Family families[], int *familyCount);
void viewFamilies(struct Family families[], int familyCount);
void updateFamily(struct Family families[], int familyCount);
void deleteFamily(struct Family families[], int *familyCount);

/* ----- disha.c ----- */
void initStock(struct Stock stock[]);
void addDonation(struct Donor donations[], int *donationCount, struct Stock stock[]);
void viewDonations(struct Donor donations[], int donationCount, struct Stock stock[]);
void showStock(struct Stock stock[]);
int countLowStock(struct Stock stock[]);

/* ----- areeba.c ----- */
int getPackType(int familySize);
void distributeAid(struct Family families[], int familyCount,
                   struct Stock stock[], int packContents[3][3]);

/* ----- mahzaib.c ----- */
void searchFamily(struct Family families[], int familyCount);
void showReport(struct Family families[], int familyCount,
                struct Donor donations[], int donationCount, struct Stock stock[]);
void saveData(struct Family families[], int familyCount,
              struct Donor donations[], int donationCount, struct Stock stock[]);
void loadData(struct Family families[], int *familyCount,
              struct Donor donations[], int *donationCount, struct Stock stock[]);
