#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "votes.txt"

void initializeVotes() {
    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
	fp = fopen(FILENAME, "w");
	if (fp == NULL) {
	    printf("Failed to create file.\n");
	    exit(1);
	}
	fprintf(fp, "BJP 0\nCONGRESS 0\nSAPA 0\nBSPA 0\nOTHERS 0\n");
	fclose(fp);
    } else {
	fclose(fp);
    }
}

void castVote() {
    int choice;
    const char *parties[] = {"BJP", "CONGRESS", "SAPA", "BSPA", "OTHERS"};
    int votes[5] = {0};

    printf("\nVote for your preferred party:\n");
    for (int i = 0; i < 5; i++) {
	printf("%d. %s\n", i + 1, parties[i]);
    }
    printf("Enter your choice (1-5): ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 5) {
	printf("Invalid choice!\n");
	return;
    }

    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
	printf("Error opening vote file.\n");
	return;
    }

    char partyName[20];
    for ( i = 0; i < 5; i++) {
	fscanf(fp, "%19s %d", partyName, &votes[i]);
    }
    fclose(fp);

    votes[choice - 1]++; // Increment vote for chosen party

    fp = fopen(FILENAME, "w");
    if (fp == NULL) {
	printf("Error writing to file.\n");
	return;
    }
    for ( i = 0; i < 5; i++) {
	fprintf(fp, "%s %d\n", parties[i], votes[i]);
    }
    fclose(fp);

    printf("Thanks for voting!\n");
}

void showResults() {
    char party[20];
    int vote;

    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
	printf("Error reading result file.\n");
	return;
    }

    printf("\n--- Voting Results ---\n");
    while (fscanf(fp, "%19s %d", party, &vote) == 2) {
	printf("%s: %d votes\n", party, vote);
    }

    fclose(fp);
}

int main() {
    int choice;
    initializeVotes();

    while (1) {
	printf("\n--- Online Voting System ---\n");
	printf("1. Cast Vote\n");
	printf("2. View Results\n");
	printf("3. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);

	switch (choice) {
	    case 1:
		castVote();
		break;
	    case 2:
		showResults();
		break;
	    case 3:
		printf("Exiting...\n");
		exit(0);
	    default:
		printf("Invalid choice. Try again.\n");
	}
    }

    return 0;
}
