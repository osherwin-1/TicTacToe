// TicTacToe.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;
const char player_1_token = 'X';
const char player_2_token = 'O';
// Function to initialize the Tic Tac Toe board
// Precondition: board is a 3x3 array of characters
// Postcondition: board is initialized with '*' in all positions
void initializeBoard(char board[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = '*';
        }
    }
}
// Function to display the Tic Tac Toe board
// Precondition: board is a 3x3 array of characters
// Postcondition: board is displayed in a formatted manner
void displayBoard(char board[3][3])
{
	cout << "    1  2  3" << endl;
	cout << "   ---------" << endl;
    for (int i = 0; i < 3; i++)
    {
		cout << "|" << i + 1 << "|";
        for (int j = 0; j < 3; j++)
        {
            cout << " " << board[i][j] << " ";
        }
        cout << endl;
    }
}
// Function to obtain the desired location of the players' token
// Precondition: row and col are integer references, board is a 3x3 array of characters
// Postcondition: row and col are set to valid indices for the board
void getLocation(int& row, int& col, char board[3][3])
{
    bool locationFound = false;
    while (!locationFound)
    {
        cout << "Enter the row number (1, 2, or 3):" << endl;
        cin >> row;
        cout << "Enter the column number (1, 2, or 3):" << endl;
        cin >> col;
        if (row >= 1 && row <= 3 && col >= 1 && col <= 3)
        {
            if (board[row - 1][col - 1] == '*')
            {
                locationFound = true;
                row -= 1;
                col -= 1;
            }
            else
            {
                cout << "That location is already taken. Please try again." << endl;
            }
        }
        else
        {
            cout << "That location is not valid. Please try again." << endl;
        }
    }
}
// Function to place the player's token on the board
// Precondition: board is a 3x3 array of characters, token is either player_1_token or player_2_token
// Postcondition: the token is placed at the specified location on the board
void placeToken(char board[3][3], char token)
{
    int row, col;
    getLocation(row, col, board);
    if (token == player_1_token)
    {
        board[row][col] = player_1_token;
    }
    else
    {
        board[row][col] = player_2_token;
    }
}
// Function to check the state of the board
// Precondition: board is a 3x3 array of characters, there are tokens on the board
// Postcondition: returns WIN, NO_SPACE, or SPACE_LEFT
string checkBoard(char board[3][3], char token)
{
    if (board[0][0] == token && board[1][1] == token && board[2][2] == token)
    {
        return "WIN";
    }
    if (board[0][2] == token && board[1][1] == token && board[2][0] == token)
    {
        return "WIN";
    }
    for (int i = 0; i < 3; i++)
    {
        if (board[0][i] == token && board[1][i] == token && board[2][i] == token)
        {
            return "WIN";
        }
        if (board[i][0] == token && board[i][1] == token && board[i][2] == token)
        {
            return "WIN";
        }
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == '*')
            {
                return "SPACE_LEFT";
            }
        }
    }
    return "NO_SPACE";
}
// Function to update the state of the board
// Precondition: board is a 3x3 array of characters
// Postcondition: returns state of board
string getBoardState(char board[3][3], char token)
{
    string state = checkBoard(board, token);
    if (state == "WIN" && token == player_1_token)
    {
        return "X_WIN";
    }
    if (state == "WIN" && token == player_2_token)
    {
        return "O_WIN";
    }
    if (state == "NO_SPACE")
    {
        return "TIE";
    }
    if (state == "SPACE_LEFT")
    {
        return "PLAY";
    }

}
int main()
{
	int row, col;
    char boardArray[3][3];
    string boardState = "PLAY";
	initializeBoard(boardArray);
    displayBoard(boardArray);
    while (boardState == "PLAY")
    {
        placeToken(boardArray, player_1_token);
        displayBoard(boardArray);
        boardState = getBoardState(boardArray, player_1_token);
        if (boardState == "X_WIN")
        {
            cout << "Player 1 Wins!" << endl;
            return 0;
        }
        if (boardState == "PLAY")
        {
            placeToken(boardArray, player_2_token);
            displayBoard(boardArray);
            boardState = getBoardState(boardArray, player_2_token);
        }
    }
    if (boardState == "X_WIN")
    {
        cout << "Player 1 Wins!" << endl;
        return 0;
    }
    if (boardState == "O_WIN")
    {
        cout << "Player 2 Wins!" << endl;
        return 0;
    }
    if (boardState == "TIE")
    {
        cout << "It's a tie!" << endl;
        return 0;
    }
}