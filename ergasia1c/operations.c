#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h> // isdigit

#include "operations.h"

static int num_accounts = 0;

ACCENT *reserve_space(ACCENT *entry)
{
	entry = realloc(entry, sizeof(ACCENT) * (num_accounts + 1));
	if (entry == NULL)
	{
#ifdef DEBUG
		printf("Reallocation error %s\n", strerror(errno));
#endif
		return NULL;
	}

	memset(entry, 0, sizeof(&entry)); // i think its good practice

	num_accounts++;

	return entry;
}

ACCENT *insert(ACCENT *entry)
{
	char code[ACCOUNTCODE_LEN],name[OWNER_LEN],time[START_DATE_LEN];

	entry = reserve_space(entry);
	if (entry != NULL)
	{
		// using scanf for testing this shall be coded using readline
		printf("Give code: ");
		scanf("%s", code);

		if (!isdigit(code[0]))
		{
#ifdef DEBUG
			printf("[insert] Code must be a digit\n");
#endif
			return NULL;
		}

		printf("Give name: ");
		scanf("%s", name);
		printf("Give date: ");
		scanf("%s", time);


		// using memcpy instead of strcpy for security
		//καθορίζεις ακριβώς πόσα bytes θέλεις να αντιγράψεις
		// Για να μην γίνει υπερχείλιση
		memcpy(entry[num_accounts-1].code, code, sizeof code);
		memcpy(entry[num_accounts-1].name, name, sizeof name);
		memcpy(entry[num_accounts-1].time, time, sizeof time);
	}

	return entry;

}

int find(char *s, ACCENT *entry)
{
	if (entry == NULL)
	{
#ifdef DEBUG
		printf("[find] Empty entry nothing to search for.\n");
#endif
		return -1;
	}

	for (int position = 0; position < num_accounts; position++)
	{
		if (!strcmp(entry[position].code, s))
			return position;
	}

	return -1;
}

void erase(ACCENT *entry)
{
	if (entry == NULL || num_accounts == 0)
	{
#ifdef DEBUG
		printf("[erase] Empty entry nothing to erase.\n");
#endif
		return;
	}

	char codeval[ACCOUNTCODE_LEN];
	printf("Give account code: ");
	scanf("%s",codeval);

	//readline(codeval, ACCOUNTCODE_LEN);

	int pos = find(codeval, entry);;
	if (pos == -1)
	{
		printf("[erase] entry not found.\n");
		return;
	}

#ifdef DEBUG
	printf("[erase] Remove %s from db.\n", codeval);
#endif

	// shift entries
	for (int i = pos; i < num_accounts - 1; i++) 
		entry[i] = entry[i + 1];


	entry = reserve_space(entry);
	if (entry == NULL)
	{
#ifdef DEBUG
		printf("[erase] failed reallocating space.\n");
#endif
		return;
	}
	num_accounts -= 2;
	
	return;
}

int readline(char str[], int n)
{
	if (n <= 0)
		return 0;

	if (fgets(str, n, stdin) == NULL)
		return 0;

	// remove '\n' and null terminate string
	int len = 0;
	while (len < n && str[len] != '\0')
	{
		if (str[len] == '\n')
		{
			str[len] = 0x00;
			break;
		}
		len++;
	}

	return len;
}

void print(ACCENT *entry)
{
	if (entry == NULL || num_accounts == 0)
	{
#ifdef DEBUG
		printf("[print] Empty entry nothing to print.\n");
#endif
		return;
	}

	printf("----- Accounts -----\n");
	for (int i = 0; i < num_accounts; i++)
	{
		printf("Code: %s\n", entry[i].code);
		printf("Name: %s\n", entry[i].name);
		printf("Date: %s\n", entry[i].time);

		printf("\n");
	}	
	printf("----------------------\n");

	return;
}

int save2File(ACCENT *entry)
{
	if (entry == NULL)
	{
#ifdef DEBUG
		printf("[save2File] Empty entry nothing to save.\n");
#endif
		return -1;
	}

	FILE *fptr = NULL;
	fptr = fopen("database.dat", "w"); // traditionally db files are .db but here he just use .dat to indicate that file contains some data.
	if (fptr == NULL)
	{
#ifdef DEBUG
		printf("[save2File] failed opening file for writing, check permitions\n");
#endif
		return -1;
	}

	for (int i = 0; i < num_accounts; i++)
		fprintf(fptr, "%s %s %s\n", entry[i].code, entry[i].name, entry[i].time);

	fclose(fptr);
	fptr = NULL;


	return -1;
}
