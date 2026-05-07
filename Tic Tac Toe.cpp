#include <iostream>
using namespace std;

const int ROWS = 3;
const int COLS = 3;

const char EMPTY = '*';
const char PLAYER_1_TOKEN = 'X';
const char PLAYER_2_TOKEN = 'O';

const int PLAY = 0;
const int TIE = 1;
const int X_WIN = 2;
const int O_WIN = 3;

const int SPACE_LEFT = 4;
const int NO_SPACE = 5;
const int WINNER = 6;

// Function prototypes
void initializeBoard(char board[][COLS]);
void displayBoard(const char board[][COLS]);
void placeToken(char token, char board[][COLS]);
void getLocation(int& row, int& col, const char board[][COLS]);
int getBoardState(char token, const char board[][COLS]);
int checkForWinner(char token, const char board[][COLS]);

int main()
{
    char board[ROWS][COLS];
    int gameState = PLAY;
    char currentToken = PLAYER_1_TOKEN;

    initializeBoard(board);

    cout << "Tic Tac Toe" << endl;
    cout << "Player 1 is X" << endl;
    cout << "Player 2 is O" << endl;

    while (gameState == PLAY)
    {
        displayBoard(board);

        if (currentToken == PLAYER_1_TOKEN)
        {
            cout << "Player 1's turn." << endl;
        }
        else
        {
            cout << "Player 2's turn." << endl;
        }

        placeToken(currentToken, board);

        gameState = getBoardState(currentToken, board);

        if (gameState == PLAY)
        {
            if (currentToken == PLAYER_1_TOKEN)
            {
                currentToken = PLAYER_2_TOKEN;
            }
            else
            {
                currentToken = PLAYER_1_TOKEN;
            }
        }
    }

    displayBoard(board);

    if (gameState == X_WIN)
    {
        cout << "Player 1 wins!" << endl;
    }
    else if (gameState == O_WIN)
    {
        cout << "Player 2 wins!" << endl;
    }
    else if (gameState == TIE)
    {
        cout << "The game is a tie!" << endl;
    }

    return 0;
}

// Initializes the board with empty spaces
void initializeBoard(char board[][COLS])
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            board[row][col] = EMPTY;
        }
    }
}

// Displays the board with row and column numbers
void displayBoard(const char board[][COLS])
{
    cout << endl;
    cout << "   1   2   3" << endl;

    for (int row = 0; row < ROWS; row++)
    {
        cout << row + 1 << "  ";

        for (int col = 0; col < COLS; col++)
        {
            cout << board[row][col];

            if (col < COLS - 1)
            {
                cout << " | ";
            }
        }

        cout << endl;

        if (row < ROWS - 1)
        {
            cout << "  ---+---+---" << endl;
        }
    }

    cout << endl;
}

// Places the current player's token on the board
void placeToken(char token, char board[][COLS])
{
    int row;
    int col;

    getLocation(row, col, board);

    board[row][col] = token;
}

// Gets and validates a board location from the user
void getLocation(int& row, int& col, const char board[][COLS])
{
    bool validLocation = false;

    while (!validLocation)
    {
        cout << "Enter row number 1-3: ";
        cin >> row;

        while (row < 1 || row > 3)
        {
            cout << "Invalid row. Enter row number 1-3: ";
            cin >> row;
        }

        cout << "Enter column number 1-3: ";
        cin >> col;

        while (col < 1 || col > 3)
        {
            cout << "Invalid column. Enter column number 1-3: ";
            cin >> col;
        }

        row--;
        col--;

        if (board[row][col] == EMPTY)
        {
            validLocation = true;
        }
        else
        {
            cout << "That location is already taken. Choose another location." << endl;
        }
    }
}

// Determines the current board state
int getBoardState(char token, const char board[][COLS])
{
    int state = checkForWinner(token, board);

    if (state == WINNER)
    {
        if (token == PLAYER_1_TOKEN)
        {
            return X_WIN;
        }
        else
        {
            return O_WIN;
        }
    }
    else if (state == NO_SPACE)
    {
        return TIE;
    }
    else
    {
        return PLAY;
    }
}

// Checks for a winner or available spaces
int checkForWinner(char token, const char board[][COLS])
{
    // Check rows
    for (int row = 0; row < ROWS; row++)
    {
        if (board[row][0] == token &&
            board[row][1] == token &&
            board[row][2] == token)
        {
            return WINNER;
        }
    }

    // Check columns
    for (int col = 0; col < COLS; col++)
    {
        if (board[0][col] == token &&
            board[1][col] == token &&
            board[2][col] == token)
        {
            return WINNER;
        }
    }

    // Check diagonals
    if (board[0][0] == token &&
        board[1][1] == token &&
        board[2][2] == token)
    {
        return WINNER;
    }

    if (board[0][2] == token &&
        board[1][1] == token &&
        board[2][0] == token)
    {
        return WINNER;
    }

    // Check for empty spaces
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (board[row][col] == EMPTY)
            {
                return SPACE_LEFT;
            }
        }
    }

    return NO_SPACE;
}