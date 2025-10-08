#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Constants -
const int MAX_WORD_LENGTH = 100;
const int MAX_GUESSES = 26;
const int MAX_MISTAKES = 7;
const char UNDERSCORE = '_';

// calculates the length of a C-string without using strlen
int getLength(char str[])
{
    int len = 0;
    while (str[len] != '\0')
    {
        len++;
    }
    return len;
}

// copies one string to another without using strcpy
void copyString(char dest[], char src[])
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// compares two strings
bool areStringsEqual(char str1[], char str2[])
{
    int i = 0;
    while (str1[i] != '\0' and str2[i] != '\0')
    {
        if (str1[i] != str2[i])
        {
            return false;
        }
        i++;
    }
    return str1[i] == '\0' and str2[i] == '\0';
}

// converts a single character to lowercase using ASCII values
char toLowerCase(char character)
{
    if (character >= 'A' && character <= 'Z')
    {
        return character + 32; 
    }
    return character;
}

// converts entire string to lowercase 
void convertToLower(char str[])
{
    int i = 0;
    while (str[i] != '\0')
    {
        str[i] = toLowerCase(str[i]);
        i++;
    }
}

// counts total number of words in the file for random selection
int countWordsInFile(const char* filename)
{
    ifstream file(filename);

    // file not found or cannot be opened
    if (!file.is_open())
    {
        return 0;
    }

    int count = 0;
    char temp[MAX_WORD_LENGTH];

    // count each line as one word
    while (file.getline(temp, MAX_WORD_LENGTH))
    {
        count++;
    }

    file.close();
    return count;
}

// loads a specific word from file based on its index (line number)
void loadWordFromFile(const char* filename, int wordIndex, char word[])
{
    ifstream file(filename);

    // error handling: file cannot be opened
    if (!file.is_open())
    {
        word[0] = '\0'; // return empty string on error
        return;
    }

    int currentIndex = 0;

    // read lines until we reach the desired index
    while (file.getline(word, MAX_WORD_LENGTH))
    {
        if (currentIndex == wordIndex)
        {
            file.close();
            return;
        }
        currentIndex++;
    }

    file.close();
    word[0] = '\0'; // return empty string if index not found
}

// initializes display array with underscores to hide the word
void initializeDisplay(char word[], char display[])
{
    int len = getLength(word);
    for (int i = 0; i < len; i++)
    {
        display[i] = UNDERSCORE;
    }
    display[len] = '\0';
}

// checks if a guessed letter exists anywhere in the target word
bool isLetterInWord(char letter, char word[])
{
    int len = getLength(word);
    for (int i = 0; i < len; i++)
    {
        // case-insensitive comparison
        if (toLowerCase(word[i]) == toLowerCase(letter))
        {
            return true;
        }
    }
    return false;
}

// reveals all positions where the guessed letter appears in the word
int updateDisplay(char letter, char word[], char display[])
{
    int len = getLength(word);
    int occurrences = 0;

    // replace underscores with the correct letter at all positions
    for (int i = 0; i < len; i++)
    {
        if (toLowerCase(word[i]) == toLowerCase(letter))
        {
            display[i] = word[i]; // preserve original case from word
            occurrences++;
        }
    }

    return occurrences; // return count for user feedback
}

// checks if all letters have been revealed (no underscores remaining)
bool isWordComplete(char display[])
{
    int len = getLength(display);
    for (int i = 0; i < len; i++)
    {
        if (display[i] == UNDERSCORE)
        {
            return false; // still has hidden letters
        }
    }
    return true; // word is complete
}

// prevents duplicate guesses by checking history
bool hasGuessedLetter(char letter, char guessed[], int guessedCount)
{
    for (int i = 0; i < guessedCount; i++)
    {
        // case-insensitive comparison
        if (toLowerCase(guessed[i]) == toLowerCase(letter))
        {
            return true;
        }
    }
    return false;
}

// draws the hangman figure based on remaining mistakes (visual feedback)
void displayHangman(int mistakesLeft)
{
    cout << "\n";

    // array stores hangman stages from full attempts to game over
    const char* hangmanStages[8][7] =
    {
        // 0 mistakes left (game over)
        {"   +---+", "   |   |", "   O   |", "  /|\\  |", "  / \\  |", "  DEAD |", " ========="},
        // 1 mistake left
        {"   +---+", "   |   |", "   O   |", "  /|\\  |", "  / \\  |", "       |", " ========="},
        // 2 mistakes left
        {"   +---+", "   |   |", "   O   |", "  /|\\  |", "  /    |", "       |", " ========="},
        // 3 mistakes left
        {"   +---+", "   |   |", "   O   |", "  /|\\  |", "       |", "       |", " ========="},
        // 4 mistakes left
        {"   +---+", "   |   |", "   O   |", "  /|   |", "       |", "       |", " ========="},
        // 5 mistakes left
        {"   +---+", "   |   |", "   O   |", "   |   |", "       |", "       |", " ========="},
        // 6 mistakes left
        {"   +---+", "   |   |", "   O   |", "       |", "       |", "       |", " ========="},
        // 7 mistakes left (start)
        {"   +---+", "   |   |", "       |", "       |", "       |", "       |", " ========="}
    };

    // select appropriate stage (7 - mistakesLeft gives correct index)
    int stage = MAX_MISTAKES - mistakesLeft;

    // display all 7 lines of the hangman figure
    for (int i = 0; i < 7; i++)
    {
        cout << hangmanStages[stage][i] << endl;
    }
}

// displays current game state: word progress, mistakes, and guessed letters
void displayGameState(char display[], int mistakesRemaining, char guessedLetters[], int guessedCount)
{
    // show current word with revealed letters
    cout << "\nWord: ";
    for (int i = 0; i < getLength(display); i++)
    {
        cout << display[i] << " ";
    }
    cout << endl;

    // show remaining chances
    cout << "Mistakes remaining: " << mistakesRemaining << endl;

    // show all previously guessed letters for reference
    if (guessedCount > 0)
    {
        cout << "Guessed letters: ";
        for (int i = 0; i < guessedCount; i++)
        {
            cout << guessedLetters[i] << " ";
        }
        cout << endl;
    }
}

// gets and validates user input for a letter guess
char getUserGuess()
{
    char guess;
    cout << "\nEnter a letter: ";
    cin >> guess;

    // clear input buffer to prevent issues with leftover characters
    cin.ignore(1000, '\n');

    return toLowerCase(guess);
}

// validates that input is a single letter (a-z)
bool isValidLetter(char letter)
{
    return (letter >= 'a' && letter <= 'z');
}

// handles a correct guess: updates display and provides feedback
bool handleCorrectGuess(char guess, char word[], char display[], int mistakesRemaining)
{
    int occurrences = updateDisplay(guess, word, display);
    cout << "\nCorrect! The letter '" << guess << "' appears " << occurrences << " time(s)." << endl;

    // check for win condition
    if (isWordComplete(display))
    {
        displayHangman(mistakesRemaining);
        cout << "\n*** CONGRATULATIONS! ***" << endl;
        cout << "You guessed the word: " << word << endl;
        cout << "You won with " << mistakesRemaining << " chances remaining!" << endl;
        return true; // game won
    }

    return false; // game continues
}

// handles an incorrect guess: decrements mistakes and provides feedback
void handleWrongGuess(char guess, int& mistakesRemaining)
{
    mistakesRemaining--;
    cout << "\nWrong! The letter '" << guess << "' is not in the word." << endl;

    if (mistakesRemaining > 0)
    {
        cout << "Mistakes remaining: " << mistakesRemaining << endl;
    }
}

// displays game over screen with the correct word
void displayGameOver(char word[])
{
    displayHangman(0);
    cout << "\n*** GAME OVER! ***" << endl;
    cout << "You ran out of chances!" << endl;
    cout << "The word was: " << word << endl;
}

// main game loop: handles all gameplay logic
void playGame(char word[])
{
    char display[MAX_WORD_LENGTH];
    char guessedLetters[MAX_GUESSES];
    int guessedCount = 0;
    int mistakesRemaining = MAX_MISTAKES;

    // prepare game: hide word and normalize case
    initializeDisplay(word, display);
    convertToLower(word);

    cout << "\n=== HANGMAN GAME ===\n";
    cout << "Guess the word! You have " << MAX_MISTAKES << " chances.\n";

    // continue until player runs out of mistakes
    while (mistakesRemaining > 0)
    {
        // display current game state
        displayHangman(mistakesRemaining);
        displayGameState(display, mistakesRemaining, guessedLetters, guessedCount);

        // get user input
        char guess = getUserGuess();

        // validate input is a letter
        if (!isValidLetter(guess))
        {
            cout << "Please enter a valid letter (a-z)!" << endl;
            continue; // skip rest of loop, ask for input again
        }

        // check for duplicate guess
        if (hasGuessedLetter(guess, guessedLetters, guessedCount))
        {
            cout << "You already guessed that letter! Try another." << endl;
            continue; // skip rest of loop, ask for input again
        }

        // record the guess
        guessedLetters[guessedCount] = guess;
        guessedCount++;

        // process the guess
        if (isLetterInWord(guess, word))
        {
            // correct guess - check if game is won
            if (handleCorrectGuess(guess, word, display, mistakesRemaining))
            {
                return; // exit game on win
            }
        }
        else
        {
            // wrong guess - decrement mistakes
            handleWrongGuess(guess, mistakesRemaining);
        }
    }

    // if loop exits, player lost
    displayGameOver(word);
}

// validates that the loaded word is not empty
bool isValidWord(char word[])
{
    return getLength(word) > 0;
}

// asks user if they want to play again
bool askPlayAgain()
{
    char response;
    cout << "\nDo you want to play again? (y/n): ";
    cin >> response;
    cin.ignore(1000, '\n'); // clear input buffer

    return toLowerCase(response) == 'y';
}

// initializes random number generator with current time as seed
void initializeRandomSeed()
{
    srand(time(0));
}

// selects a random word from the file
bool selectRandomWord(const char* filename, int totalWords, char word[])
{
    int randomIndex = rand() % totalWords;
    loadWordFromFile(filename, randomIndex, word);

    return isValidWord(word);
}

int main()
{
    // initialize random number generation
    initializeRandomSeed();

    const char* filename = "words.txt";

    cout << "=== WELCOME TO HANGMAN ===\n" << endl;

    // load and validate word file
    int totalWords = countWordsInFile(filename);

    if (totalWords == 0)
    {
        cout << "Error: Could not open file '" << filename << "'" << endl;
        cout << "Make sure the file exists and contains words (one per line)." << endl;
        return 1; // exit with error code
    }

    cout << "Loaded " << totalWords << " words from file." << endl;

    // main game loop: allows multiple rounds
    do
    {
        char word[MAX_WORD_LENGTH];

        // select random word from file
        if (!selectRandomWord(filename, totalWords, word))
        {
            cout << "Error reading word from file." << endl;
            return 1; // exit with error code
        }

        // play one round of the game
        playGame(word);

    } while (askPlayAgain());

    cout << "\nThanks for playing! Goodbye!" << endl;

    return 0; // successful execution
}