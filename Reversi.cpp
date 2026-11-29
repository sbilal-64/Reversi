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
}
int main()
{
    char board[8][8];
    initBoard(board, 8);
    displayBoard(board, 8);
    return 0;
}