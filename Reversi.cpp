#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

void initBoard(char board[][8], int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            board[i][j] = '.';
        }
    }
    // Standard starting pos for both B and W in the center of the grid
    board[3][3] = 'W';
    board[3][4] = 'B';
    board[4][3] = 'B';
    board[4][4] = 'W';

}

int countDiscs(char board[][8], int size, char colour)
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (board[i][j] == colour)
            {
                count++;
            }
        }
    }
    return count;
}

void displayBoard(char board[][8], int size)
{
    cout << "  ";
    for (int i = 0; i < size; i++)
    {
        cout << char(97 + i) << ' ';
    }
    cout << endl;
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ' ';
        for (int j = 0; j < size; j++)
        {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
    cout << "\nBlack: " << countDiscs(board, size, 'B') << "   White: " << countDiscs(board, size, 'W') << endl;
}
int main()
{
    char board[8][8];
    initBoard(board, 8);
    displayBoard(board, 8);
    return 0;
}
