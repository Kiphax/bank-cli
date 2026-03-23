#include <stdio.h>
#include <stdlib.h>

#include "operations.h"

static ACCENT *db = NULL;
//Η μεταβλητή db παραμένει στην ίδια θέση μνήμης σε όλη τη διάρκεια του προγράμματος
static void print_menu()
{
	printf("1. Insert Account\n");
	printf("2. Delete Account\n");
	printf("3. Print Accounts\n");
	printf("4. Save Accounts In File\n");
	printf("5. Exit\n");

	printf("Enter Choice: ");
}

int main()
{
	unsigned int ch;

	do {
		print_menu();

		scanf("%u", &ch);

		switch (ch)
		{
			case OPT_INSERT:
				db = insert(db);
				break;
			case OPT_DELETE:
				erase(db);
				break;
			case OPT_PRINT:
				print(db);
				break;
			case OPT_SAVE:
				save2File(db);
				break;
		}
	} while (ch != 5);

	free(db);
	db = NULL;  //"dangling pointer" (δείκτης που δείχνει σε μη έγκυρη μνήμη).

	return EXIT_SUCCESS;
}
