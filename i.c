/*
=========================================================================================
Program Name  : Hangman Game
File Name     : games/hangman.c
Description   : A simple command-line Hangman game where the player guesses letters
                to find the hidden word before running out of tries.
=========================================================================================

🎯 Problem Statement:
Implement a word-guessing game that randomly selects a secret word and allows
the user to guess one letter at a time. The player wins if they guess all
letters before exceeding the maximum number of tries.

📥 Input:
User inputs one letter per turn.

📤 Output:
Displays the current guessed word, remaining tries, and hangman visuals.

💡 Example Run:
------------------------------------------
Welcome to Hangman!
Hint: A popular Italian dish

Word: _ _ _ _ _ 
Enter a letter: p
Good guess!

Word: p _ _ _ _ 
Enter a letter: z
Good guess!

Word: p i z z a
🎉 Congratulations! You've guessed the word: pizza
------------------------------------------

🧮 Time Complexity: O(N) — where N is the length of the word.
📦 Space Complexity: O(1)

⚙️ Compilation:
    gcc -o hangman hangman.c

🚀 Run:
    ./hangman
=========================================================================================
*/

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRIES 6

// Structure to store word and its hint
struct WordWithHint {
    char word[MAX_WORD_LENGTH];
    char hint[MAX_WORD_LENGTH];
};

// Function declarations
void displayWord(const char secretWord[], const bool guessedLetters[]);
void drawHangman(int tries);
bool isWordGuessed(const char secretWord[], const bool guessedLetters[]);

// Main driver code
int main() {
    srand(time(NULL)); // Seed random generator

    // Word bank
    struct WordWithHint wordList[] = {
        {"geeksforgeeks", "Computer coding platform"},
        {"elephant", "A large mammal with a trunk"},
        {"pizza", "A popular Italian dish"},
        {"beach", "Sandy shore by the sea"},
        {"notebook", "Used by students to write notes"},
        {"rainbow", "Appears after rain"}
    };

    int totalWords = sizeof(wordList) / sizeof(wordList[0]);
    int wordIndex = rand() % totalWords;

    const char *secretWord = wordList[wordIndex].word;
    const char *hint = wordList[wordIndex].hint;
    int wordLength = strlen(secretWord);

    bool guessedLetters[26] = {false}; // Track guessed letters
    int tries = 0;

    printf("\n======================================\n");
    printf("🎮 Welcome to Hangman Game!\n");
    printf("💡 Hint: %s\n", hint);
    printf("======================================\n");

    while (tries < MAX_TRIES) {
        printf("\n");
        displayWord(secretWord, guessedLetters);
        drawHangman(tries);

        char guess;
        printf("Enter a letter: ");
        scanf(" %c", &guess);
        guess = tolower(guess);

        // Input validation
        if (guess < 'a' || guess > 'z') {
            printf("❌ Please enter a valid alphabet (a-z).\n");
            continue;
        }

        // Check if already guessed
        if (guessedLetters[guess - 'a']) {
            printf("⚠️  You've already guessed '%c'. Try again.\n", guess);
            continue;
        }

        guessedLetters[guess - 'a'] = true;

        // Check if guess is in word
        bool found = false;
        for (int i = 0; i < wordLength; i++) {
            if (secretWord[i] == guess) {
                found = true;
            }
        }

        if (found) {
            printf("✅ Good guess!\n");
        } else {
            printf("❌ The letter '%c' is not in the word.\n", guess);
            tries++;
        }

        if (isWordGuessed(secretWord, guessedLetters)) {
            printf("\n🎉 Congratulations! You've guessed the word: %s\n", secretWord);
            break;
        }
    }

    if (tries >= MAX_TRIES) {
        drawHangman(tries);
        printf("\n💀 Game Over! You've run out of tries.\n");
        printf("The correct word was: %s\n", secretWord);
    }

    printf("\nThanks for playing Hangman! 😄\n");
    return 0;
}

// Function to display current progress of guessed word
void displayWord(const char secretWord[], const bool guessedLetters[]) {
    printf("Word: ");
    bool allRevealed = true;
    for (int i = 0; secretWord[i] != '\0'; i++) {
        if (guessedLetters[secretWord[i] - 'a']) {
            printf("%c ", secretWord[i]);
        } else {
            printf("_ ");
            allRevealed = false;
        }
    }
    printf("\n");
    if (!allRevealed) {
        printf("Keep guessing!\n");
    }
}

// Function to check if full word is guessed
bool isWordGuessed(const char secretWord[], const bool guessedLetters[]) {
    for (int i = 0; secretWord[i] != '\0'; i++) {
        if (!guessedLetters[secretWord[i] - 'a']) {
            return false;
        }
    }
    return true;
}

// Function to display the hangman stages
void drawHangman(int tries) {
    const char *hangmanParts[] = {
        "     _________",
        "    |         |",
        "    |         O",
        "    |        /|\\",
        "    |        / \\",
        "    |"
    };

    printf("\n");
    for (int i = 0; i < tries && i < 6; i++) {
        printf("%s\n", hangmanParts[i]);
    }
    printf("\nRemaining tries: %d\n", MAX_TRIES - tries);
}
