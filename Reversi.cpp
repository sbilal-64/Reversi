#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

void initBoard(char board[][8], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            board[i][j] = '.';
        }
    }
    // Standard starting pos for both B and W in the center of the grid
    board[3][3] = 'W';
    board[3][4] = 'B';
    board[4][3] = 'B';
    board[4][4] = 'W';

}

int countDiscs(char board[][8], int size, char colour) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == colour) {
                count++;
            }
        }
    }
    return count;
}

char switchPlayer(char colour) {
    if (colour == 'B') {
        return 'W';
    }
    return 'B';
}

bool parseMove(string move_txt, int &row, int &col, int board_size) {
    if (move_txt.size() != 2) {
        return false;
    }

    char colChar = move_txt[0];
    char rowChar = move_txt[1];

    if (colChar < 'a' || colChar > 'a' + board_size - 1) {
        return false;
    }
    if (rowChar < '1' || rowChar > '1' + board_size - 1) {
        return false;
    }

    col = colChar - 'a';
    row = rowChar - '1';
    return true;
}


void displayBoard(char board[][8], int size) {
    cout << "  ";
    for (int i = 0; i < size; i++) {
        cout << char(97 + i) << ' ';
    }
    cout << endl;
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ' ';
        for (int j = 0; j < size; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
    cout << "\nBlack: " << countDiscs(board, size, 'B') << "   White: " << countDiscs(board, size, 'W') << endl;
}

int main() {
    char board[8][8];
    char turn = 'B';
    string input;
    int row, col;

    initBoard(board, 8);

    while (true) {
        displayBoard(board, 8);

        cout << "\n" << turn << "'s turn to move. Enter a move (eg d3) : ";
        cin >> input;
        if (!cin) {
            break;
        }

        if (!parseMove(input, row, col, 8)) {
            cout << "Invalid input. Please use a letter from a-h and a number from 1-8, e.g. d3.\n\n";
            continue;
        }
        turn = switchPlayer(turn);
        cout << "\n";
    }
    return 0;
}
