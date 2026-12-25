/*
 * Save the Flower  (Hangman Word Game using Strings and Arrays)
 * 26GE005 Problem Solving Using C - Mini Project
 *
 * Guess the hidden word one letter at a time.
 * The flower has 6 petals. Every wrong guess drops one petal.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TOPICS 3
#define WORDS 6
#define LEN 20
#define PETALS 6

/* function declarations */
void readLine(char text[], int size);
void showFlower(int petals);
void showWord(char word[], int found[]);
int  isComplete(char word[], int found[]);
int  playRound(char word[], char hint[]);
int  playAlone(void);
int  playWithFriend(void);
void showRules(void);

/* reads one full line typed by the user and removes the Enter key */
void readLine(char text[], int size)
{
    int ch;

    if (fgets(text, size, stdin) == NULL) {
        exit(0);                      /* no more input, so stop */
    }
    if (strchr(text, '\n') == NULL) {
        /* line was too long, throw away the extra letters */
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
    text[strcspn(text, "\n")] = '\0';
}

/* draws the flower. A petal is shown only if it has not fallen */
void showFlower(int petals)
{
    char p[PETALS];
    int i;

    for (i = 0; i < PETALS; i++) {
        if (i < petals)
            p[i] = '@';
        else
            p[i] = ' ';
    }

    printf("\n        %c   %c\n", p[0], p[1]);
    printf("      %c  (O)  %c\n", p[5], p[2]);
    printf("        %c   %c\n", p[4], p[3]);
    printf("          |\n");
    printf("        \\ | /\n");
    printf("     ____\\|/____\n");
    printf("     Petals left: %d\n", petals);
}

/* shows the letters already found and _ for the others */
void showWord(char word[], int found[])
{
    int i;

    printf("\n     Word: ");
    for (i = 0; word[i] != '\0'; i++) {
        if (found[i] == 1)
            printf("%c ", word[i]);
        else
            printf("_ ");
    }
    printf("\n");
}

/* returns 1 when every letter of the word has been found */
int isComplete(char word[], int found[])
{
    int i;

    for (i = 0; word[i] != '\0'; i++) {
        if (found[i] == 0)
            return 0;
    }
    return 1;
}

/* plays one word. returns the petals left (0 means the player lost) */
int playRound(char word[], char hint[])
{
    int found[LEN] = {0};     /* 1 = this position is guessed */
    char used[30] = "";       /* letters already typed        */
    char input[LEN];
    int petals = PETALS;
    int hintTaken = 0;
    int count = 0;            /* number of letters in used[]  */
    int i, correct;
    char guess;

    while (petals > 0 && isComplete(word, found) == 0) {
        showFlower(petals);
        showWord(word, found);
        printf("     Letters used: %s\n", used);
        printf("\nType a letter (or ? for a hint): ");
        readLine(input, LEN);

        /* hint costs one petal and can be taken only once */
        if (strcmp(input, "?") == 0) {
            if (hintTaken == 1) {
                printf("Hint again: %s\n", hint);
            } else if (petals == 1) {
                printf("Only one petal left, no hint now!\n");
            } else {
                hintTaken = 1;
                petals--;
                printf("Hint: %s (one petal fell)\n", hint);
            }
            continue;
        }

        if (strlen(input) != 1 || !isalpha((unsigned char)input[0])) {
            printf("Please type only ONE letter.\n");
            continue;
        }

        guess = tolower((unsigned char)input[0]);

        if (strchr(used, guess) != NULL) {
            printf("You already tried '%c'. No petal lost.\n", guess);
            continue;
        }
        used[count] = guess;
        count++;
        used[count] = '\0';

        /* check every position, a letter can come more than once */
        correct = 0;
        for (i = 0; word[i] != '\0'; i++) {
            if (word[i] == guess) {
                found[i] = 1;
                correct = 1;
            }
        }

        if (correct == 1) {
            printf("Yes! '%c' is there.\n", guess);
        } else {
            petals--;
            printf("Oh no, '%c' is not there. A petal fell.\n", guess);
        }
    }

    showFlower(petals);
    if (petals > 0)
        printf("\nYou saved the flower! The word was: %s\n", word);
    else
        printf("\nAll petals fell. The word was: %s\n", word);

    return petals;
}

/* computer picks a random word from the chosen topic */
int playAlone(void)
{
    char words[TOPICS][WORDS][LEN] = {
        {"mango", "banana", "papaya", "guava", "orange", "pineapple"},
        {"tiger", "elephant", "rabbit", "peacock", "giraffe", "monkey"},
        {"library", "canteen", "compiler", "hostel", "record", "semester"}
    };
    char hints[TOPICS][WORDS][50] = {
        {"King of fruits", "Yellow and curved", "Orange inside, black seeds",
         "Green outside, many small seeds", "Full of vitamin C",
         "Has a crown of leaves"},
        {"Our national animal", "Has a long trunk", "Loves carrots",
         "Our national bird", "Very long neck", "Jumps on trees"},
        {"Keep silence here", "Best place at break time",
         "It finds our errors", "Home away from home",
         "We write our lab work in it", "Six months of study"}
    };
    char input[LEN];
    int topic, n;

    printf("\nPick a topic: 1.Fruits  2.Animals  3.College\n");
    printf("Your choice: ");
    readLine(input, LEN);
    topic = atoi(input) - 1;

    if (topic < 0 || topic >= TOPICS) {
        printf("No such topic.\n");
        return -1;                    /* game not played */
    }

    n = rand() % WORDS;
    return playRound(words[topic][n], hints[topic][n]);
}

/* one player types a secret word, the other one guesses it */
int playWithFriend(void)
{
    char word[LEN];
    char hint[50];
    int i, ok;

    do {
        printf("\nFriend, type a secret word (guesser, look away!): ");
        readLine(word, LEN);

        ok = strlen(word) >= 2;
        for (i = 0; word[i] != '\0'; i++) {
            if (!isalpha((unsigned char)word[i]))
                ok = 0;
            word[i] = tolower((unsigned char)word[i]);
        }
        if (ok == 0)
            printf("Use at least 2 letters. No spaces or numbers.\n");
    } while (ok == 0);

    printf("Now type a small hint: ");
    readLine(hint, 50);

    /* push the secret word up and out of sight */
    for (i = 0; i < 50; i++)
        printf("\n");

    return playRound(word, hint);
}

void showRules(void)
{
    printf("\n--- HOW TO PLAY ---\n");
    printf("1. Guess the word one letter at a time.\n");
    printf("2. The flower has %d petals. A wrong letter drops one.\n", PETALS);
    printf("3. Type ? for a hint. It also costs one petal.\n");
    printf("4. Your score is the number of petals you save.\n");
}

int main(void)
{
    char input[LEN];
    int choice, left;
    int won = 0, lost = 0, score = 0;

    srand(time(NULL));        /* so the word changes every time */

    do {
        printf("\n====== SAVE THE FLOWER ======\n");
        printf("1. Play alone\n");
        printf("2. Play with a friend\n");
        printf("3. How to play\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        readLine(input, LEN);
        choice = atoi(input);
        left = -1;

        switch (choice) {
            case 1: left = playAlone(); break;
            case 2: left = playWithFriend(); break;
            case 3: showRules(); break;
            case 4: printf("\nBye! Keep your flowers safe.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }

        /* update the score only if a word was played */
        if (left >= 0) {
            if (left > 0)
                won++;
            else
                lost++;
            score = score + left;
            printf("Won: %d  Lost: %d  Score: %d\n", won, lost, score);
        }
    } while (choice != 4);

    return 0;
}
