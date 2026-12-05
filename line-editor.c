
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 500

char **lines = NULL;
int lineCount = 0;
int capacity = 0;

void resizeArray() {
    if (lineCount >= capacity) {
        capacity = (capacity == 0) ? 5 : capacity * 2;
        lines = realloc(lines, capacity * sizeof(char *));

        if (lines == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
    }
}

void insertLine(int position, char text[]) {
    if (position < 1 || position > lineCount + 1) {
        printf("Invalid line number!\n");
        return;
    }

    resizeArray();

    for (int i = lineCount; i >= position; i--) {
        lines[i] = lines[i - 1];
    }

    lines[position - 1] = malloc(strlen(text) + 1);

    if (lines[position - 1] == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    strcpy(lines[position - 1], text);
    lineCount++;

    printf("Line inserted successfully!\n");
}

void deleteLine(int position) {
    if (position < 1 || position > lineCount) {
        printf("Invalid line number!\n");
        return;
    }

    free(lines[position - 1]);

    for (int i = position - 1; i < lineCount - 1; i++) {
        lines[i] = lines[i + 1];
    }

    lineCount--;
    printf("Line deleted successfully!\n");
}

void displayDocument() {
    if (lineCount == 0) {
        printf("Document is empty.\n");
        return;
    }

    printf("\n----- DOCUMENT -----\n");

    for (int i = 0; i < lineCount; i++) {
        printf("%d. %s\n", i + 1, lines[i]);
    }
}

void searchWord(char word[]) {
    int found = 0;

    for (int i = 0; i < lineCount; i++) {
        if (strstr(lines[i], word) != NULL) {
            printf("Found in line %d: %s\n", i + 1, lines[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Word not found.\n");
    }
}

void saveFile(char filename[]) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Unable to save file.\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        fprintf(file, "%s\n", lines[i]);
    }

    fclose(file);
    printf("Document saved successfully!\n");
}

void loadFile(char filename[]) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Unable to open file.\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        free(lines[i]);
    }

    lineCount = 0;

    char buffer[MAX_LINE];

    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = '\0';

        if (lineCount == capacity) {
            resizeArray();
        }

        lines[lineCount] = malloc(strlen(buffer) + 1);

        if (lines[lineCount] == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }

        strcpy(lines[lineCount], buffer);
        lineCount++;
    }

    fclose(file);
    printf("Document loaded successfully!\n");
}

void wordCount() {
    int count = 0;

    for (int i = 0; i < lineCount; i++) {
        int insideWord = 0;

        for (int j = 0; lines[i][j] != '\0'; j++) {
            if (isspace((unsigned char)lines[i][j])) {
                insideWord = 0;
            } else if (!insideWord) {
                count++;
                insideWord = 1;
            }
        }
    }

    printf("Total words: %d\n", count);
}

int main() {
    int choice, position;
    char text[MAX_LINE];
    char filename[100];
    char word[100];

    while (1) {
        printf("\n===== SIMPLE LINE EDITOR =====\n");
        printf("1. Insert a line\n");
        printf("2. Delete a line\n");
        printf("3. Display document\n");
        printf("4. Search a word\n");
        printf("5. Save document\n");
        printf("6. Load document\n");
        printf("7. Word count\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        getchar();

        switch (choice) {
            case 1:
                printf("Enter line number: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid line number!\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    break;
                }
                getchar();

                printf("Enter text: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';

                insertLine(position, text);
                break;

            case 2:
                printf("Enter line number to delete: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid line number!\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    break;
                }
                getchar();

                deleteLine(position);
                break;

            case 3:
                displayDocument();
                break;

            case 4:
                printf("Enter word to search: ");
                fgets(word, sizeof(word), stdin);
                word[strcspn(word, "\n")] = '\0';
                searchWord(word);
                break;

            case 5:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0';
                saveFile(filename);
                break;

            case 6:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0';
                loadFile(filename);
                break;

            case 7:
                wordCount();
                break;

            case 8:
                for (int i = 0; i < lineCount; i++) {
                    free(lines[i]);
                }
                free(lines);
                printf("Exiting editor. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
