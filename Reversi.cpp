#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <ctime>
#include <cstdlib>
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

char switchPlayer(char colour)
{
    if (colour == 'B')
    {
        return 'W';
    }
    return 'B';
}

bool parseMove(string move_txt, int &row, int &col, int board_size)
{
    if (move_txt.size() != 2)
    {
        return false;
    }

    char colChar = move_txt[0];
    char rowChar = move_txt[1];

    if (colChar < 'a' || colChar > 'a' + board_size - 1)
    {
        return false;
    }
    if (rowChar < '1' || rowChar > '1' + board_size - 1)
    {
        return false;
    }

    col = colChar - 'a';
    row = rowChar - '1';
    return true;
}

bool inBounds(int row, int col, int size)
{
    return row >= 0 && row < size && col >= 0 && col < size;
}

int countFlips(char board[][8], int size, int row, int col, char colour)
{
    if (!inBounds(row, col, size))
    {
        return 0;
    }
    if (board[row][col] != '.')
    {
        return 0;
    }

    char opponent = switchPlayer(colour);
    int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int total = 0;
    for (int d = 0; d < 8; d++)
    {
        int r = row + dr[d];
        int c = col + dc[d];
        int caught = 0;

        while (inBounds(r, c, size) && board[r][c] == opponent)
        {
            caught++;
            r += dr[d];
            c += dc[d];
        }

        if (caught > 0 && inBounds(r, c, size) && board[r][c] == colour)
        {
            total += caught;
        }
    }
    return total;
}

bool isValidMove(char board[][8], int size, int row, int col, char colour)
{
    return countFlips(board, size, row, col, colour) > 0;
}

int getValidMoves(char board[][8], int size, char colour, int rows[], int cols[])
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (isValidMove(board, size, i, j, colour))
            {
                rows[count] = i;
                cols[count] = j;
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

void printBoard(char board[][8], int size, char colour)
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
            if (board[i][j] == '.' && isValidMove(board, size, i, j, colour))
            {
                cout << "* ";
            }
            else
            {
                cout << board[i][j] << " ";
            }
        }
        cout << endl;
    }

    cout << "\nBlack: " << countDiscs(board, size, 'B')
         << "   White: " << countDiscs(board, size, 'W') << endl;

    int rows[64];
    int cols[64];
    int n = getValidMoves(board, size, colour, rows, cols);

    cout << colour << "'s legal moves:";
    if (n == 0)
    {
        cout << " none";
    }
    for (int k = 0; k < n; k++)
    {
        cout << " " << char('a' + cols[k]) << rows[k] + 1;
    }
    cout << endl;
}

bool makeMove(char board[][8], int size, int row, int col, char colour)
{
    if (!isValidMove(board, size, row, col, colour))
    {
        return false;
    }

    char opponent = switchPlayer(colour);
    int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    board[row][col] = colour;

    for (int d = 0; d < 8; d++)
    {
        int r = row + dr[d];
        int c = col + dc[d];
        int caught = 0;

        while (inBounds(r, c, size) && board[r][c] == opponent)
        {
            caught++;
            r += dr[d];
            c += dc[d];
        }

        if (caught > 0 && inBounds(r, c, size) && board[r][c] == colour)
        {
            for (int step = 1; step <= caught; step++)
            {
                board[row + step * dr[d]][col + step * dc[d]] = colour;
            }
        }
    }
    return true;
}

struct GameState
{
    char board[8][8];
    char turn;
    bool vsComputer;
    char computerColour;
    int difficulty;
};

bool randomMove(char board[][8], int size, char colour, int &row, int &col)
{
    int rows[64];
    int cols[64];
    int n = getValidMoves(board, size, colour, rows, cols);
    if (n == 0)
    {
        return false;
    }
    int k = rand() % n;
    row = rows[k];
    col = cols[k];
    return true;
}

bool computerMove(char board[][8], int size, char colour, int &row, int &col)
{
    int rows[64];
    int cols[64];
    int n = getValidMoves(board, size, colour, rows, cols);
    if (n == 0)
    {
        return false;
    }

    int bestIndex = 0;
    int bestFlips = -1;
    for (int k = 0; k < n; k++)
    {
        int flips = countFlips(board, size, rows[k], cols[k], colour);
        if (flips > bestFlips)
        {
            bestFlips = flips;
            bestIndex = k;
        }
    }
    row = rows[bestIndex];
    col = cols[bestIndex];
    return true;
}

bool hasMoves(char board[][8], int size, char colour)
{
    int rows[64];
    int cols[64];
    return getValidMoves(board, size, colour, rows, cols) > 0;
}

bool isGameOver(char board[][8], int size, char turn)
{
    if (hasMoves(board, size, turn))
    {
        return false;
    }
    if (hasMoves(board, size, switchPlayer(turn)))
    {
        return false;
    }
    return true;
}

void printWinner(char board[][8], int size)
{
    int black = countDiscs(board, size, 'B');
    int white = countDiscs(board, size, 'W');

    cout << "\nGame over.";
    cout << "\nBlack: " << black << " discs,   White: " << white << " discs." << endl;
    if (black > white)
    {
        cout << "Black wins!\n";
    }
    else if (white > black)
    {
        cout << "White wins!\n";
    }
    else
    {
        cout << "The game is a  draw.\n";
    }
}
bool saveGame(string filename, GameState g)
{
    ofstream fout(filename);
    if (!fout)
    {
        return false;
    }

    fout << "REVERSI 1\n"; // this is the format im using for validation when we read this file to load the game.
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            fout << g.board[i][j];
        }
        fout << "\n";
    }
    fout << g.turn << "\n";
    fout << (g.vsComputer ? 1 : 0) << "\n";
    fout << g.computerColour << " " << g.difficulty << "\n";
    return true;
}
void stripChar(string &s)
{
    if (s.size() > 0 && s[s.size() - 1] == '\r')
    {
        s = s.substr(0, s.size() - 1);
    }
}

bool loadGame(string filename, GameState &g)
{
    ifstream fin(filename);
    if (!fin)
    {
        return false;
    }

    string line;
    if (!getline(fin, line))
    {
        return false;
    }
    stripChar(line);
    if (line != "REVERSI 1")
    {
        return false;
    }

    char newBoard[8][8];
    for (int i = 0; i < 8; i++)
    {
        if (!getline(fin, line))
        {
            return false;
        }
        stripChar(line);
        if ((int)line.size() != 8)
        {
            return false;
        }
        for (int j = 0; j < 8; j++)
        {
            char ch = line[j];
            if (ch != 'B' && ch != 'W' && ch != '.')
            {
                return false;
            }
            newBoard[i][j] = ch;
        }
    }

    if (!getline(fin, line))
    {
        return false;
    }
    stripChar(line);
    if (line != "B" && line != "W")
    {
        return false;
    }
    char newTurn = line[0];

    if (!getline(fin, line))
    {
        return false;
    }
    stripChar(line);
    if (line != "0" && line != "1")
    {
        return false;
    }
    bool newVsComputer = (line[0] == '1');

    char newComputerColour = 'W';
    int newDifficulty = 1;
    char fileColour;
    int fileDifficulty;
    if (fin >> fileColour >> fileDifficulty)
    {
        if (fileColour == 'B' || fileColour == 'W')
        {
            newComputerColour = fileColour;
        }
        if (fileDifficulty == 0 || fileDifficulty == 1)
        {
            newDifficulty = fileDifficulty;
        }
    }

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            g.board[i][j] = newBoard[i][j];
        }
    }
    g.turn = newTurn;
    g.vsComputer = newVsComputer;
    g.computerColour = newComputerColour;
    g.difficulty = newDifficulty;
    return true;
}

void printHelp()
{
    cout << "\nHere are the Game Commands:\n"
         << "  a move like d3  - file a-h then rank 1-8\n"
         << "  hint            - show the move the computer would play\n"
         << "  save            - save the game to a text file called save.txt\n"
         << "  load            - load the game from save.txt\n"
         << "  help            - show this help menu\n"
         << "  quit            - leave the current game\n\n";
}

void playGame(GameState &g) {
    while (true) {
        printBoard(g.board, 8, g.turn);
        if (isGameOver(g.board, 8, g.turn)) {
            printWinner(g.board, 8);
            break;
        }

        if (!hasMoves(g.board, 8, g.turn)) {
            cout << "\n" << g.turn << " has no legal move - pass.\n";
            g.turn = switchPlayer(g.turn);
            continue;
        }

        if (g.vsComputer && g.turn == g.computerColour) {
            int r = 0;
            int c = 0;
            bool found = false;
            if (g.difficulty == 0) {
                found = randomMove(g.board, 8, g.turn, r, c);
            }
            else {
                found = computerMove(g.board, 8, g.turn, r, c);
            }
            if (!found) {
                break;
            }

            makeMove(g.board, 8, r, c, g.turn);
            cout << "\nComputer (" << g.turn << ") plays "
                 << char('a' + c) << r + 1 << "\n";

            g.turn = switchPlayer(g.turn);
            continue;
        }

        cout << "\n" << g.turn << "'s turn to move. Enter a move (eg d3) : ";
        string input;
        if (!(cin >> input)) {
            return;
        }

        for (int i = 0; i < (int)input.size(); i++) {
            if (input[i] >= 'A' && input[i] <= 'Z') {
                input[i] = input[i] - 'A' + 'a';
            }
        }

        if (input == "help") {
            printHelp();
            continue;
        }
        if (input == "quit") {
            return;
        }

        if (input == "hint") {
            int r = 0;
            int c = 0;
            if (computerMove(g.board, 8, g.turn, r, c)) {
                int flips = countFlips(g.board, 8, r, c, g.turn);
                cout << "Hint: " << char('a' + c) << r + 1
                     << " (flips " << flips << ")\n";
            }
            continue;
        }

        if (input == "save") {
            if (saveGame("save.txt", g)) {
                cout << "Saved to save.txt\n";
            }

            else {
                cout << "Could not save.\n";
            }
            continue;
        }

        if (input == "load") {
            if (loadGame("save.txt", g)) {
                cout << "Loaded save.txt\n";
            }

            else {
                cout << "Could not load save.txt\n";
            }
            continue;
        }

        int row = 0;
        int col = 0;
        if (!parseMove(input, row, col, 8)) {
            cout << "Invalid input. Please use a letter from a-h and a number from 1-8, e.g. d3.\n\n";
            continue;
        }

        if (!isValidMove(g.board, 8, row, col, g.turn)) {
            cout << "That square is not a legal move.\n\n";
            continue;
        }

        makeMove(g.board, 8, row, col, g.turn);
        g.turn = switchPlayer(g.turn);
    }
}

void showMenu() {
    cout << "\n========== REVERSI ==========\n"
         << "1. Two-player game\n"
         << "2. Play against computer\n"
         << "3. Load saved game\n"
         << "4. Help\n"
         << "5. Quit\n"
         << "Choose an option : ";
}

int main() {
    srand((unsigned int)time(0));

    while (true) {
        showMenu();
        string choice;
        if (!(cin >> choice)) {
            break;
        }

        if (choice == "1") {
            GameState g;
            initBoard(g.board, 8);
            g.turn = 'B';
            g.vsComputer = false;
            g.computerColour = 'W';
            g.difficulty = 1;
            playGame(g);
        }

        else if (choice == "2") {
            GameState g;
            initBoard(g.board, 8);
            g.turn = 'B';
            g.vsComputer = true;
            string difficultyChoice;
            cout << "Difficulty level (1: Easy, 2: Medium): ";
            cin >> difficultyChoice;
            if (difficultyChoice == "1") {
                g.difficulty = 0;
            }
            else {
                g.difficulty = 1;
            }

            string sideChoice;
            cout << "Play as (B)Black or (W)White: ";
            cin >> sideChoice;
            char human = 'B';
            if (!sideChoice.empty() && (sideChoice[0] == 'W' || sideChoice[0] == 'w')) {
                human = 'W';
            }
            g.computerColour = switchPlayer(human);

            playGame(g);
        }

        else if (choice == "3") {
            GameState g;
            initBoard(g.board, 8);
            g.turn = 'B';
            g.vsComputer = false;
            g.computerColour = 'W';
            g.difficulty = 1;

            if (loadGame("save.txt", g)) {
                cout << "Loaded game from save.txt\n";
                playGame(g);
            }

            else {
                cout << "Could not load the game from save.txt\n";
            }
        }

        else if (choice == "4") {
            printHelp();
        }

        else if (choice == "5") {
            break;
        }

        else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
