#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct wordStat {
    char name[40];
    int count;
};

// function pointer type for the analysis functions
typedef void (*Analysis)(struct wordStat *stats, int unique);

// total number of words (adding up the counts)
void count_words(struct wordStat *stats, int unique) {
    int total = 0;
    for (struct wordStat *p = stats; p < stats + unique; p++) {
        total += p->count;
    }
    printf("Total words: %d\n", total);
    printf("Unique words: %d\n", unique);
}

void longest_word(struct wordStat *stats, int unique) {
    struct wordStat *longest = stats;
    for (struct wordStat *p = stats; p < stats + unique; p++) {
        if (strlen(p->name) > strlen(longest->name)) {
            longest = p;
        }
    }
    printf("Longest word: %s (%d letters)\n", longest->name, (int)strlen(longest->name));
}

void most_frequent(struct wordStat *stats, int unique) {
    struct wordStat *best = stats;
    for (struct wordStat *p = stats; p < stats + unique; p++) {
        if (p->count > best->count) {
            best = p;
        }
    }
    printf("Most frequent word: %s (appears %d times)\n", best->name, best->count);
}

//check every unique word for palindromes
void find_palindromes(struct wordStat *stats, int unique) {
    int found = 0;
    printf("Palindromes in the text:\n");
    for (struct wordStat *p = stats; p < stats + unique; p++) {
        int len = strlen(p->name);
        int isPalin = 1;
        // compare letters from both ends moving inwards
        for (int i = 0; i < len / 2; i++) {
            if (p->name[i] != p->name[len - 1 - i]) {
                isPalin = 0;
                break;
            }
        }
        if (isPalin && len > 1) {
            printf("  %s\n", p->name);
            found++;
        }
    }
    if (found == 0) {
        printf("  none found\n");
    }
}

int main(void) {
    // paragraph from https://quillbot.com/courses/introduction-to-english-literacy-and-composition-b/chapter/text-the-perfect-paragraph/
  char paragraph[] = "Granovetter begins by looking at balance theory. In brief, balance theory tells us that if an actor, A, is strongly tied to both B and C, it is extremely likely that B and C are, sooner or later, going to be tied to each other (1973:1363).\n Granovetter argues that because of this, bridge ties between cliques are always weak ties (1973:1364). Weak ties may not necessarily be bridges, but Granovetter argues that bridges will be weak. This is because if two actors share a strong tie, they will draw in their other strong relations and will eventually form a clique. The only way, therefore, that people in different cliques can be connected is through weak ties that do not have the strength to draw together all the “friends of friends.";

    printf("Student ID: ALU006666\n");
    printf("Custom Analysis: Palindrome Detection\n\n");

    int choice;
    printf("1. Use my chosen paragraph\n");
    printf("2. Type your own text\n");
    printf("Choice: ");
    scanf("%d", &choice);
    getchar(); // remove leftover newline

    // dynamically allocate memory for the text
    char *text = malloc(1000);
    if (text == NULL) {
        printf("malloc failed\n");
        return 1;
    }

    if (choice == 2) {
        printf("Enter your text:\n");
        fgets(text, 1000, stdin);
    } else {
        strcpy(text, paragraph); 
    }

    printf("\nText stored at memory address: %p\n", (void *)text);

    // dynamically allocated array for the word statistics
    int capacity = 50;
    int unique = 0;
    struct wordStat *stats = malloc(capacity * sizeof(struct wordStat));
    if (stats == NULL) {
        printf("malloc failed\n");
        free(text);
        return 1;
    }

    // split the text into words using pointer traversal
    char *p = text;
    while (*p != '\0') {
        // skip anything that is not a letter
        while (*p != '\0' && !isalpha((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }

        // copy the word into a buffer in lowercase
        char word[40];
        int len = 0;
        while (*p != '\0' && isalpha((unsigned char)*p) && len < 39) {
            word[len] = tolower((unsigned char)*p);
            len++;
            p++;
        }
        word[len] = '\0';

        // check if we already have this word
        int found = 0;
        for (int i = 0; i < unique; i++) {
            if (strcmp(stats[i].name, word) == 0) {
                stats[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            // grow the array if it is full
            if (unique == capacity) {
                capacity = capacity * 2;
                stats = realloc(stats, capacity * sizeof(struct wordStat));
                if (stats == NULL) {
                    printf("realloc failed\n");
                    free(text);
                    return 1;
                }
            }
            strcpy(stats[unique].name, word);
            stats[unique].count = 1;
            unique++;
        }
    }

    printf("Word array stored at memory address: %p\n", (void *)stats);

    // table of function pointers for the analyses
    Analysis funcs[4] = {
        count_words,
        longest_word,
        most_frequent,
        find_palindromes
    };

    while (1) {
        printf("\nMENU\n");
        printf("1. Count words\n");
        printf("2. Longest word\n");
        printf("3. Most frequent word\n");
        printf("4. Palindrome detection (custom)\n");
        printf("5. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            break;
        }
        if (choice == 5) {
            break;
        }
        if (choice >= 1 && choice <= 4) {
            printf("\n");
            funcs[choice - 1](stats, unique); // call through the pointer table
        } else {
            printf("Invalid choice.\n");
        }
    }

    free(text);
    free(stats);
    printf("Goodbye.\n");
    return 0;
}
