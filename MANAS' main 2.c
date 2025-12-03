#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

void drawHangman(int wrong)
{
    printf("\n");
    printf("  ____\n");
    printf("  |      |\n");
    printf("  |      %c\n", (wrong >= 1 ? 'O' : ' '));
    printf("  |     %c%c%c\n",
           (wrong >= 3 ? '/' : ' '),
           (wrong >= 2 ? '|' : ' '),
           (wrong >= 4 ? '\\' : ' '));
    printf("  |     %c %c\n",
           (wrong >= 5 ? '/' : ' '),
           (wrong >= 6 ? '\\' : ' '));
    printf("  |\n");
    printf("_|____\n\n");
}

int main()
{
    srand(time(NULL));

    const char *words[] = {
        "computer", "hangman", "programming", "player", "school",
        "science", "keyboard", "laptop", "window", "internet"
    };

    int wordCount = sizeof(words) / sizeof(words[0]);
    const char *word = words[rand() % wordCount];

    int len = strlen(word);
    char guessed[26] = {0};
    char display[50];

    for (int i = 0; i < len; i++)
        display[i] = '_';
    display[len] = '\0';

    int wrong = 0;
    int won = 0;

    while (wrong < 6)
    {
        drawHangman(wrong);
        printf("Word: %s\n", display);
        printf("Guessed letters: %s\n", guessed);
        printf("Guess a letter: ");

        char guess;
        scanf(" %c", &guess);
        guess = tolower(guess);

        // Check repetition
        if (strchr(guessed, guess))
        {
            printf("You already guessed that!\n");
            continue;
        }

        // Add guess to guessed list
        int lenG = strlen(guessed);
        guessed[lenG] = guess;
        guessed[lenG + 1] = '\0';

        // Check match
        int found = 0;
        for (int i = 0; i < len; i++)
        {
            if (word[i] == guess)
            {
                display[i] = guess;
                found = 1;
            }
        }

        if (!found)
        {
            wrong++;
            printf("Wrong guess!\n");
        }
        else
        {
            printf("Correct!\n");
        }

        // Check win
        if (strcmp(display, word) == 0)
        {
            won = 1;
            break;
        }
    }

    drawHangman(wrong);

    if (won)
        printf("\nYOU WIN! The word was: %s\n", word);
    else
        printf("\nYOU LOST! The word was: %s\n", word);

    return 0;
}

