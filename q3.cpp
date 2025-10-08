#include <iostream>
using namespace std;

// Constants for board dimensions and player symbols for better maintainability
const int BOARD_SIZE = 3;
const char PLAYER_X = 'X';
const char PLAYER_O = 'O';
const char EMPTY = ' ';

// class for modularity
class TicTacToe 
{
private:
    char board[BOARD_SIZE][BOARD_SIZE]; // Game board
    char currentPlayer; // Current player's symbol (X or O)

    // Initializes the game board with empty spaces
    void initializeBoard() 
    {
        for (int i = 0; i < BOARD_SIZE; i++) 
        {
            for (int j = 0; j < BOARD_SIZE; j++) 
            {
                board[i][j] = EMPTY;
            }
        }
    }

    // Displays the current state of the game board
    void displayBoard()
    {
        cout << endl;
        for (int i = 0; i < BOARD_SIZE; i++) 
        {
            cout << " ";
            for (int j = 0; j < BOARD_SIZE; j++) 
            {
                cout << board[i][j];
                if (j < BOARD_SIZE - 1)
                {
                    cout << " | ";
                }
            }
            cout << endl;
            if (i < BOARD_SIZE - 1) cout << "---+---+---" << endl;
        }
        cout << endl;
    }

    // Checks if the board is completely filled
    bool isBoardFull()
    {
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            for (int j = 0; j < BOARD_SIZE; j++) 
            {
                if (board[i][j] == EMPTY) 
                {
                    return false;
                }
            }
        }
        return true;
    }

    // Checks if the specified player has won
    bool checkWin(char player) 
    {
        // Check rows
        for (int i = 0; i < BOARD_SIZE; i++) 
        {
            if (board[i][0] == player and board[i][1] == player and board[i][2] == player)
            {
                return true;
            }
        }

        // Check columns
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[0][j] == player and board[1][j] == player and board[2][j] == player) 
            {
                return true;
            }
        }

        // Check diagonals
        if (board[0][0] == player and board[1][1] == player and board[2][2] == player) 
        {
            return true;
        }
        if (board[0][2] == player and board[1][1] == player and board[2][0] == player)
        {
            return true;
        }

        return false;
    }

    // to place a player's mark at the specified position
    bool placeMark(int row, int col)
    {
        // Validate board boundaries
        if (row < 0 or row >= BOARD_SIZE or col < 0 or col >= BOARD_SIZE)
        {
            cout << "Invalid position! Please enter row and column between 1 and " << BOARD_SIZE << endl;
            return false;
        }
        // Check if position is already occupied
        if (board[row][col] != EMPTY) 
        {
            cout << "Position already occupied! Choose another position.\n";
            return false;
        }
        board[row][col] = currentPlayer;
        return true;
    }

    // Switches the current player
    void switchPlayer() 
    {
        if (currentPlayer == PLAYER_X) 
        {
            currentPlayer = PLAYER_O;
        }
        else
        {
            currentPlayer = PLAYER_X;
        }
    }

    // Validates and retrieves player input for row and column
    bool getValidInput(int& row, int& col)
    {
        cout << "Player " << currentPlayer << ", enter your move (row and column: 1 1 for top-left): ";
        if (!(cin >> row >> col)) 
        {
            cout << "Invalid input! Please enter two numbers.\n";
            cin.clear();
            cin.ignore(10000, '\n'); // Clear input buffer with fixed size
            return false;
        }
        // Convert to 0-based indexing
        row--;
        col--;
        return true;
    }

public:
    // Constructor: Initializes the game with player X starting
    TicTacToe() 
    {
        currentPlayer = PLAYER_X;
        initializeBoard();
    }

    // Runs the game loop
    void play() 
    {
        bool gameEnded = false;
        char playAgain;

        do 
        {
            // Reset game state for new game
            initializeBoard();
            currentPlayer = PLAYER_X;
            gameEnded = false;

            // Main game loop
            while (!gameEnded) 
            {
                displayBoard();
                int row, col;

                // Get and validate player input
                while (!getValidInput(row, col))
                {
                    // Loop until valid input is received
                }

                // Attempt to place the player's mark
                if (!placeMark(row, col))
                {
                    continue;
                }

                // Check game status
                displayBoard();

                cout << "\n\n=====================================================================================================\n\n";
                if (checkWin(currentPlayer))
                {
                    cout << "Player " << currentPlayer << " wins the game!\n";
                    gameEnded = true;
                }
                else if (isBoardFull())
                {
                    cout << "Game Drawn!\n";
                    gameEnded = true;
                }
                else 
                {
                    switchPlayer();
                }
            }

            // Ask if players want to play again
            cout << "Do you want to play again? (y/n): ";
            cin >> playAgain;
            cin.ignore(10000, '\n'); // Clear input buffer with fixed size
        } while (playAgain == 'y' || playAgain == 'Y');
    }
};

// Main function to start the game
int main()
{
    TicTacToe game;
    cout << "Welcome to Tic-Tac-Toe!\n";
    cout << "Enter row and column numbers (1 to " << BOARD_SIZE << ") to make a move." << endl;
    game.play();
    cout << "Thanks for playing!\n";
    return 0;
}