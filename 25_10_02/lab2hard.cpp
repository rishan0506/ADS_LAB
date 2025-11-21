#include <iostream>
using namespace std;

// Function to check if the board is valid and determine winners
bool isValidTicTacToe(char board[3][3], bool& xWins, bool& oWins) {
    int countX = 0, countO = 0;

    // Count Xs and Os
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') countX++;
            else if (board[i][j] == 'O') countO++;
        }
    }

    // Rule 1: X goes first
    if (!(countX == countO || countX == countO + 1))
        return false;

    xWins = false;
    oWins = false;

    // Define all 8 winning combinations (row, col, diagonal)
    int wins[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}}, // rows
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}}, // cols
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}                        // diagonals
    };

    // Check each winning combination
    for (int k = 0; k < 8; k++) {
        char first = board[wins[k][0][0]][wins[k][0][1]];
        if (first != '-' &&
            first == board[wins[k][1][0]][wins[k][1][1]] &&
            first == board[wins[k][2][0]][wins[k][2][1]]) {
            if (first == 'X') xWins = true;
            else oWins = true;
        }
    }

    // Rule 2: Both cannot win simultaneously
    if (xWins && oWins) return false;

    // Rule 3: X wins → countX == countO + 1
    if (xWins && countX != countO + 1) return false;

    // Rule 4: O wins → countX == countO
    if (oWins && countX != countO) return false;

    return true;
}

int main() {
    char board[3][3];
    bool xWins, oWins;

    cout << "Enter Tic-Tac-Toe board (use X, O, or - for empty):" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cin >> board[i][j];
            // Optional input validation
            if (board[i][j] != 'X' && board[i][j] != 'O' && board[i][j] != '-') {
                cout << "Invalid input! Use X, O, or -." << endl;
                return 0;
            }
        }
    }

    cout << "\nYour board:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }

    if (isValidTicTacToe(board, xWins, oWins)) {
        cout << "\nValid board position!" << endl;
        if (xWins) cout << "X wins!" << endl;
        else if (oWins) cout << "O wins!" << endl;
        else cout << "Game is in progress or it's a draw!" << endl;
    }
    else {
        cout << "\nInvalid board position!" << endl;
    }

    return 0;
}
