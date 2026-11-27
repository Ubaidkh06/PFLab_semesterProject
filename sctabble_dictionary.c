#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// prototypes
void addWord();
void delete();
void removeWord();
int verifyWord(char *searchWord);
void calculatePoints(char *word);
void clearStdin();

int main(void)
{
	// variables
	int option;
	int exit = 0;
	int verification;
	char searchWord[50];
	char input[5];
	int flag;
	int i;
	
	printf("****************************************************************************\n");
	printf("Welcome to the terminal based Scrabble Word Validator and Score Calculator!\n");
	printf("****************************************************************************\n");
	do
	{
		flag = 0;
		
		printf("\n	 1. %-30s |", "Add a word to dictionary");
		printf("\n	------------------------------------");
		printf("\n	 2. %-30s |", "Remove a word from dictionary");
		printf("\n	------------------------------------");
		printf("\n	 3. %-30s |", "Verify word");
		printf("\n	------------------------------------");
		printf("\n	 4. %-30s |", "Delete the dictionary");
		printf("\n	------------------------------------");
		printf("\n	 5. %-30s |", "Exit program");
		printf("\n	------------------------------------\n");
		
//		do
//		{
//			printf("\nEnter a number to execute command (1-5): ");
//			scanf("%d", &option);
//		}
//		while (option > 5 || option < 1);

		do
		{
			printf("\nEnter a number to execute command (1-5): ");
			fgets(input, sizeof(input), stdin);
			
			if (strchr(input, '\n') == NULL)
			{
				clearStdin();
			}

			if (strlen(input) == 2)
			{
				if (input[0] <= '5' && input[0] >= '1')
				{
					flag = 1;
					option = input[0] - '1' + 1;
				}
				else
				{
					printf("\n-----------------------------------------------------------------------------------------------------------------\n");
					printf("|		error: Invalid input. Enter a single number from 1 to 5 (without any whitespaces).		|\n");
					printf("-----------------------------------------------------------------------------------------------------------------\n");
				}
			}
			else
			{
				printf("\n-----------------------------------------------------------------------------------------------------------------\n");
				printf("|		error: Invalid input. Enter a single number from 1 to 5 (without any whitespaces).		|\n");
				printf("-----------------------------------------------------------------------------------------------------------------\n");
			}
		}
		while (flag == 0);
			
		
		switch(option)
		{
			case 1:
				addWord();
				break;
			
			case 2:
				removeWord();
				break;
			
			case 3:
				printf("	Enter a word to search if it exists and calculate points: ");
				scanf("%49s", searchWord);
				clearStdin();
				
				for (i = 0; i < strlen(searchWord); i++)
				{
					searchWord[i] = tolower(searchWord[i]);
				}
				verification = verifyWord(searchWord);
				
				if (verification == 1)
				{
					printf("\n-----------------------------------------\n");
					printf("|		Valid Word		|\n");
					calculatePoints(searchWord);
				}
				else if (verification == 0)
				{
					printf("\n-----------------------------------------\n");
					printf("|		Invalid Word		|\n");
					printf("-----------------------------------------\n");
				}
				else
				{
					
				}

				break;
				
			case 4:
				delete();
				break;
				
			case 5:
				exit = 1;
				break;					
				
			default:
				printf("\n-----------------------------------------------------------------------------------------------------------------\n");
				printf("|		error: Invalid input. Enter a single number from 1 to 5 (without any whitespaces).		|\n");
				printf("\n-----------------------------------------------------------------------------------------------------------------\n");
				return 1;
		}
	}
	while (exit == 0);
}


void delete()
{
	char confirm;
	printf("\n-------------------------------------------------\n");
	printf("|		!!!!! CAUTION !!!!!		|\n");
	printf("-------------------------------------------------\n");
	printf("This will whipe the dictionary out, are you sure you want to procede? (enter y for yes, any other character for no): ");
	scanf(" %c", &confirm);
	clearStdin();
	
	if (confirm == 'y' || confirm == 'Y')
	{
		FILE *fptr = fopen("dictionary.txt", "w");
		fclose(fptr);
		printf("\n---------------------------------------------------------\n");
		printf("|		Dictionary successfully deleted		|\n");
		printf("---------------------------------------------------------\n");
	}
}


void addWord()
{
	char putWord[50]; 
	int temp;
	int word_count = 0;
	int flag = 0;
	int i, j;

	printf("	Enter a word to add in dictionary: ");
	scanf("%49s", putWord);
	clearStdin();
	
	for (i = 0; i < strlen(putWord); i++)
	{
		putWord[i] = tolower(putWord[i]);
	}
	
	FILE *fptr = fopen("dictionary.txt", "r");
	
	if (fptr == NULL)
	{
		printf("\n-------------------------------------------------------------------------\n");
		printf("|		error: dictionary.txt is missing.		|\n");
		printf("-------------------------------------------------------------------------\n");
		return;
	}

	do
	{
		temp = fgetc(fptr);
		if (temp == '\n')
		{
			word_count++;
		}
	}
	while (temp != EOF);

	char **words = malloc(sizeof(char*) * word_count); //////////////////////////////////////////////////////////////////// words = malloc(sizeof(char) * word_count * 50)
	
	if (words == NULL)
	{
		printf("\n-------------------------------------------------------------------------\n");
		printf("|		error: Malloc failed		|\n");
		printf("-------------------------------------------------------------------------\n");
		return;
	}

	rewind(fptr);
	for (i = 0; i < word_count; i++)
	{
		words[i] = malloc(sizeof(char) * 50);
		if (words[i] == NULL)
		{
			printf("\n-------------------------------------------------------------------------\n");
			printf("|		error: Malloc failed		|\n");
			printf("-------------------------------------------------------------------------\n");
			for(j = 0; j < i; j++)
			{
				free(words[j]);
			}
			free(words);
			return;
		}
		fscanf(fptr, "%s", words[i]);
		
		if (strcmp(words[i], putWord) == 0)
		{
				printf("\n-------------------------------------------------------------------------\n");
				printf("|		word \"%s\" already exists inside dictionary		|\n", putWord);
				printf("-------------------------------------------------------------------------\n");
			fclose(fptr);
			
			for (j = 0; j < i; j++)
			{
				free(words[j]);
			}
			free(words);
			return;
		}
	}

	fclose(fptr);
	
	fptr = fopen("dictionary.txt", "w");
	
	for (i = 0; i < word_count; i++)
	{
		if (strcmp(words[i], putWord) > 0 && flag == 0)
		{
			flag = 1;
			fputs(putWord, fptr);
			fputc('\n', fptr);
		}
		fputs(words[i], fptr);
		fputc('\n', fptr);
		
	}
	
	if (flag == 0)
	{
		fputs(putWord, fptr);
		fputc('\n', fptr);
	}
	
	printf("\n-------------------------------------------------------------------------\n");
	printf("|		word \"%s\" successfully added to dictionary		|\n", putWord);
	printf("-------------------------------------------------------------------------\n");

	fclose(fptr);
	
	for (j = 0; j < word_count; j++)
	{
		free (words[j]);
	}
	free(words);
}


void removeWord()
{
	char removeWord[50]; 
	int temp;
	int word_count = 0;
	int flag = 0;
	int i, j;

	printf("	Enter a word to remove from dictionary: ");
	scanf("%49s", removeWord);
	clearStdin();
	
	for (i = 0; i < strlen(removeWord); i++)
	{
		removeWord[i] = tolower(removeWord[i]);
	}
	
	FILE *fptr = fopen("dictionary.txt", "r");
	
	if (fptr == NULL)
	{
		printf("\n-------------------------------------------------------------------------\n");
		printf("|		error: dictionary.txt is missing.		|\n");
		printf("-------------------------------------------------------------------------\n");
		return;
	}

	do
	{
		temp = fgetc(fptr);
		if (temp == '\n')
		{
			word_count++;
		}
	}
	while (temp != EOF);
	
	char **words = malloc(sizeof(char*) * word_count);
	if (words == NULL)
	{
			printf("\n-------------------------------------------------------------------------\n");
			printf("|		error: Malloc failed		|\n");
			printf("-------------------------------------------------------------------------\n");
		return;
	}
	
	rewind(fptr);
	for (i = 0; i < word_count; i++)
	{
		words[i] = malloc(sizeof(char) * 50);
		if (words[i] == NULL)
		{
			printf("\n-------------------------------------------------------------------------\n");
			printf("|		error: Malloc failed		|\n");
			printf("-------------------------------------------------------------------------\n");
			for (j = 0; j < i; j++)
			{
				free(words[j]);
			}
			free(words);
			return;
		}
		fscanf(fptr, "%s", words[i]);
		
		if (strcmp(words[i], removeWord) == 0)
		{
			flag = 1;
		}
	}
	
	fclose(fptr);
		
	if (flag == 0)
	{
		printf("\n-------------------------------------------------------------------------\n");
		printf("|		word \"%s\" does not exist inside dictionary		|\n", removeWord);
		printf("-------------------------------------------------------------------------\n");
	}
	else
	{
		fptr = fopen("dictionary.txt", "w");
		for (i = 0; i < word_count; i++)
		{
			if (strcmp(words[i], removeWord) == 0)
			{
				continue;
			}
			fputs(words[i], fptr);
			fputc('\n', fptr);
		}
		printf("\n-------------------------------------------------------------------------\n");
		printf("|		word \"%s\" successfully removed from dictionary		|\n", removeWord);
		printf("-------------------------------------------------------------------------\n");
	}	
	
	for (j = 0; j < word_count; j++)
	{
		free(words[j]);
	}
	free(words);
	
	fclose(fptr);
}


int verifyWord(char *searchWord)
{
	char travWord[50];
	
	FILE *fptr = fopen("dictionary.txt", "r");
	
	if (fptr == NULL)
	{
		printf("\n-------------------------------------------------------------------------\n");
		printf("|		error: dictionary.txt is missing.		|\n");
		printf("-------------------------------------------------------------------------\n");		
		return -1;
	}
	

	while (fscanf(fptr, "%s", travWord) != EOF)
	{
		if (strcmp(searchWord, travWord) == 0)
		{
			// correct word, so calculate points
			fclose(fptr);
			return 1;
		}
	}
	
	fclose(fptr);
	return 0;
	
}


void calculatePoints(char *word)
{
	int points = 0;
	int i;
	int value[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
	
	for (i = 0; i < strlen(word); i++)
	{
		points += value[word[i] - 'a'];
	
	}
	printf("|		Points: %d		|\n", points);
	printf("-----------------------------------------\n");
}

void clearStdin()
{
	int c;
	do
	{
		c = getchar();
	}
	while (c != '\n' && c != EOF);
}
