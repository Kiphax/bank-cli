#pragma once

#define ACCOUNTCODE_LEN 12
#define OWNER_LEN 50
#define START_DATE_LEN 12

#define OPT_INSERT 1
#define OPT_DELETE 2
#define OPT_PRINT 3
#define OPT_SAVE 4

typedef struct accountentry
{
	char code[ACCOUNTCODE_LEN];
	char name[OWNER_LEN];
	char time[START_DATE_LEN];
} ACCENT;

// extern int num_accounts; /* num_accounts only used in one file i don't see reason use extern. */

ACCENT *reserve_space(ACCENT *);
ACCENT *insert(ACCENT *);
void erase(ACCENT *);
void print(ACCENT *);
int save2File(ACCENT *);

int readline(char str[], int n);
