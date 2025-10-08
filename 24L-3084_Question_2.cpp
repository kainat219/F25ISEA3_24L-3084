// l243084_Question_2.cpp
// --------------------------------------------------------------
// Project: Hangman Game
// Description: Console-based Hangman game that allows the player 
//              to guess letters of a randomly selected word. 
//              Player can make up to 7 incorrect guesses.
// --------------------------------------------------------------

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <windows.h>


using namespace std;

// --------------------------------------------------------------
// Function: setColor
// Purpose:  Sets the console text color using Windows API.
// --------------------------------------------------------------
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Constants for maximum word and guessed letter limits
const int MAX_WORDS = 100;
const int MAX_GUESSED = 26;

// --------------------------------------------------------------
// Function: loadWordsFromFile
// Purpose:  Loads words from the provided file into an array.
// Returns:  Total number of words successfully loaded.
// --------------------------------------------------------------
int loadWordsFromFile(const string& filename, string words[]) {
    ifstream file(filename);
    string word;
    int count = 0;

    if (!file.is_open()) {
        setColor(12);
        cout << "Error: Could not open file '" << filename << "'" << endl;
        setColor(7);
        return 0;
    }

    while (getline(file, word) && count < MAX_WORDS) {
        if (!word.empty()) {
            words[count++] = word;
        }
    }

    file.close();
    return count;
}

// --------------------------------------------------------------
// Function: selectRandomWord
// Purpose:  Randomly selects and returns one word from the array.
// --------------------------------------------------------------
string selectRandomWord(const string words[], int wordCount) {
    if (wordCount == 0) return "";
    int randomIndex = rand() % wordCount;
    return words[randomIndex];
}

// --------------------------------------------------------------
// Function: initializeGuessedWord
// Purpose:  Creates a blank string (underscores) of same length
//           as the word to represent unguessed letters.
// --------------------------------------------------------------
string initializeGuessedWord(int wordLength) {
    string guessed(wordLength, '_');
    return guessed;
}

// --------------------------------------------------------------
// Function: displayGameState
// Purpose:  Displays the current progress of the game including:
//           - Guessed word (with letters/underscores)
//           - Remaining mistakes
//           - Letters guessed so far
// --------------------------------------------------------------
void displayGameState(const string& guessedWord, int remainingMistakes,
    const char guessedLetters[], int guessedCount) {
    setColor(5);
    cout << "\n____________________________________" << endl;
    setColor(7);

    setColor(11);
    cout << "Word: ";
    setColor(7);
    for (char c : guessedWord) {
        cout << c << " ";
    }
    cout << endl;

    setColor(14);
    cout << "Remaining mistakes: " << remainingMistakes << endl;
    setColor(7);

    if (guessedCount > 0) {
        setColor(10);
        cout << "Guessed letters: ";
        setColor(7);
        for (int i = 0; i < guessedCount; i++) {
            cout << guessedLetters[i] << " ";
        }
        cout << endl;
    }

    setColor(5);
    cout << "____________________________________" << endl;
    setColor(7);
}

// --------------------------------------------------------------
// Function: isLetterGuessed
// Purpose:  Checks if a letter has already been guessed previously.
// --------------------------------------------------------------
bool isLetterGuessed(char letter, const char guessedLetters[], int guessedCount) {
    for (int i = 0; i < guessedCount; i++) {
        if (guessedLetters[i] == letter) return true;
    }
    return false;
}

// --------------------------------------------------------------
// Function: updateGuessedWord
// Purpose:  Updates the guessed word if the guessed letter exists
//           in the target word. Returns true if found.
// --------------------------------------------------------------
bool updateGuessedWord(const string& word, char letter, string& guessedWord) {
    bool found = false;
    for (int i = 0; i < word.length(); i++) {
        if (tolower(word[i]) == tolower(letter)) {
            guessedWord[i] = word[i];
            found = true;
        }
    }
    return found;
}

// --------------------------------------------------------------
// Function: isWordComplete
// Purpose:  Determines whether the player has successfully guessed
//           all letters of the word.
// --------------------------------------------------------------
bool isWordComplete(const string& guessedWord) {
    for (char c : guessedWord) {
        if (c == '_') return false;
    }
    return true;
}

// --------------------------------------------------------------
// Function: displayInstructions
// Purpose:  Displays introductory game instructions to the player.
// --------------------------------------------------------------
void displayInstructions() {
    setColor(11);
    cout << "========================================================================================================================\n";
    cout << "                                                HANGMAN GAME\n";
    cout << "========================================================================================================================\n";
    setColor(7);
    cout << "Guess the hidden word one letter at a time." << endl;
    cout << "You can make a maximum of 7 mistakes before the game ends." << endl;
    cout << "------------------------------------------------------------------------------------------------------------------------\n";
}

// --------------------------------------------------------------
// Function: playHangman
// Purpose:  Main gameplay loop that handles user input, checks
//           guesses, updates game state, and displays results.
// --------------------------------------------------------------
void playHangman(const string& word) {
    const int MAX_MISTAKES = 7;
    int remainingMistakes = MAX_MISTAKES;
    string guessedWord = initializeGuessedWord(word.length());
    char guessedLetters[MAX_GUESSED];
    int guessedCount = 0;
    char guess;

    displayInstructions();

    // Core game loop
    while (remainingMistakes > 0 && !isWordComplete(guessedWord)) {
        displayGameState(guessedWord, remainingMistakes, guessedLetters, guessedCount);

        setColor(13);
        cout << "\nEnter a letter: ";
        setColor(7);
        cin >> guess;

        // Validate alphabetic input
        if (!isalpha(guess)) {
            setColor(12);
            cout << "Invalid input. Please enter a letter (A-Z)." << endl;
            setColor(7);
            continue;
        }

        guess = tolower(guess);

        // Prevent duplicate guesses
        if (isLetterGuessed(guess, guessedLetters, guessedCount)) {
            setColor(6);
            cout << "You already guessed '" << guess << "'. Try another letter." << endl;
            setColor(7);
            continue;
        }

        guessedLetters[guessedCount++] = guess;

        // Check if letter is part of the word
        if (updateGuessedWord(word, guess, guessedWord)) {
            setColor(10);
            cout << "Good guess! '" << guess << "' is in the word." << endl;
            setColor(7);
        }
        else {
            remainingMistakes--;
            setColor(12);
            cout << "Wrong guess! '" << guess << "' is not in the word." << endl;
            setColor(7);
            if (remainingMistakes > 0) {
                setColor(14);
                cout << "Remaining mistakes: " << remainingMistakes << endl;
                setColor(7);
            }
        }
    }

    // Display final game state and result
    displayGameState(guessedWord, remainingMistakes, guessedLetters, guessedCount);

    if (isWordComplete(guessedWord)) {
        setColor(10);
        cout  << "\n*** CONGRATULATIONS! You won! ***" << endl;
        setColor(7);
        setColor(11);
        cout << "The correct word was: " << word << endl;
        setColor(7);
    }
    else {
        setColor(12);
        cout << "\n*** GAME OVER! You lost! ***" << endl;
        setColor(7);
        setColor(11);
        cout << "The correct word was: " << word << endl;
        setColor(7);
    }
}

// --------------------------------------------------------------
// Function: main
// Purpose:  Entry point of the program. Loads words, selects one
//           randomly, and starts the Hangman game.
// --------------------------------------------------------------
int main() {
    srand(static_cast<unsigned int>(time(0))); // Initialize random seed

    string filename = "Question_2.txt";
    string words[MAX_WORDS];

    int wordCount = loadWordsFromFile(filename, words);

    if (wordCount == 0) {
        setColor(12);
        cout << "No words found in file. Please create '" << filename
            << "' with words (one per line)." << endl;
        setColor(7);
        return 1;
    }

    string word = selectRandomWord(words, wordCount);
    playHangman(word);

    return 0;
}
