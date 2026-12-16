#include <SFML/Graphics.hpp>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 8;
const float CELL = 68.f;
const float MARGIN = 38.f;
const float TOP = 60.f;
const float BOARD_PIXELS = CELL * SIZE;
const float WINDOW_WIDTH = MARGIN * 2 + BOARD_PIXELS;
const float WINDOW_HEIGHT = TOP + BOARD_PIXELS + 76;
const float MENU_X = 160.f;
const float MENU_Y = 230.f;
const float MENU_W = 300.f;
const float MENU_H = 56.f;
const float MENU_GAP = 16.f;

void initBoard(char board[][8], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            board[i][j] = '.';
        }
    }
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

bool inBounds(int row, int col, int size) {
    return row >= 0 && row < size && col >= 0 && col < size;
}

int countFlips(char board[][8], int size, int row, int col, char colour) {
    if (!inBounds(row, col, size)) {
        return 0;
    }
    if (board[row][col] != '.') {
        return 0;
    }

    char opponent = switchPlayer(colour);
    int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int total = 0;
    for (int d = 0; d < 8; d++) {
        int r = row + dr[d];
        int c = col + dc[d];
        int caught = 0;

        while (inBounds(r, c, size) && board[r][c] == opponent) {
            caught++;
            r += dr[d];
            c += dc[d];
        }

        if (caught > 0 && inBounds(r, c, size) && board[r][c] == colour) {
            total += caught;
        }
    }
    return total;
}

bool isValidMove(char board[][8], int size, int row, int col, char colour) {
    return countFlips(board, size, row, col, colour) > 0;
}

int getValidMoves(char board[][8], int size, char colour, int rows[], int cols[]) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (isValidMove(board, size, i, j, colour)) {
                rows[count] = i;
                cols[count] = j;
                count++;
            }
        }
    }
    return count;
}

bool hasMoves(char board[][8], int size, char colour) {
    int rows[64];
    int cols[64];
    return getValidMoves(board, size, colour, rows, cols) > 0;
}

bool makeMove(char board[][8], int size, int row, int col, char colour) {
    if (!isValidMove(board, size, row, col, colour)) {
        return false;
    }

    char opponent = switchPlayer(colour);
    int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    board[row][col] = colour;

    for (int d = 0; d < 8; d++) {
        int r = row + dr[d];
        int c = col + dc[d];
        int caught = 0;

        while (inBounds(r, c, size) && board[r][c] == opponent) {
            caught++;
            r += dr[d];
            c += dc[d];
        }

        if (caught > 0 && inBounds(r, c, size) && board[r][c] == colour) {
            for (int step = 1; step <= caught; step++) {
                board[row + step * dr[d]][col + step * dc[d]] = colour;
            }
        }
    }
    return true;
}

struct GameState {
    char board[8][8];
    char turn;
    bool vsComputer;
    char computerColour;
    int difficulty;
};

bool randomMove(char board[][8], int size, char colour, int &row, int &col) {
    int rows[64];
    int cols[64];
    int n = getValidMoves(board, size, colour, rows, cols);
    if (n == 0) {
        return false;
    }
    int k = rand() % n;
    row = rows[k];
    col = cols[k];
    return true;
}

bool computerMove(char board[][8], int size, char colour, int &row, int &col) {
    int rows[64];
    int cols[64];
    int n = getValidMoves(board, size, colour, rows, cols);
    if (n == 0) {
        return false;
    }

    int bestIndex = 0;
    int bestFlips = -1;
    for (int k = 0; k < n; k++) {
        int flips = countFlips(board, size, rows[k], cols[k], colour);
        if (flips > bestFlips) {
            bestFlips = flips;
            bestIndex = k;
        }
    }
    row = rows[bestIndex];
    col = cols[bestIndex];
    return true;
}

bool loadFont(sf::Font &font) {
    const char *paths[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/calibri.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/Library/Fonts/Arial.ttf"
    };
    for (int i = 0; i < 8; i++) {
        if (font.loadFromFile(paths[i])) {
            return true;
        }
    }
    return false;
}

void startGame(GameState &g, bool vsComputer, int difficulty) {
    initBoard(g.board, 8);
    g.turn = 'B';
    g.vsComputer = vsComputer;
    g.computerColour = 'W';
    g.difficulty = difficulty;
}

bool settleTurn(char board[][8], char &turn, bool &gameOver) {
    if (hasMoves(board, 8, turn)) {
        return false;
    }
    if (!hasMoves(board, 8, switchPlayer(turn))) {
        gameOver = true;
        return false;
    }
    turn = switchPlayer(turn);
    return true;
}

void computerTurn(GameState &g, bool &gameOver, int &lastRow, int &lastCol, string &notice) {
    while (!gameOver && g.vsComputer && g.turn == g.computerColour) {
        int row = 0;
        int col = 0;
        bool found = false;
        if (g.difficulty == 0) {
            found = randomMove(g.board, 8, g.turn, row, col);
        }
        else {
            found = computerMove(g.board, 8, g.turn, row, col);
        }
        if (!found) {
            break;
        }

        char computer = g.turn;
        makeMove(g.board, 8, row, col, g.turn);
        lastRow = row;
        lastCol = col;

        string square = "";
        square += char('a' + col);
        square += to_string(row + 1);

        g.turn = switchPlayer(g.turn);
        char nextPlayer = g.turn;
        if (settleTurn(g.board, g.turn, gameOver)) {
            notice = "Computer (" + string(1, computer) + ") played " + square
                   + "; " + string(1, nextPlayer) + " passes.";
        }
        else {
            notice = "Computer (" + string(1, computer) + ") played " + square + ".";
        }
    }
}

void drawText(sf::RenderWindow &window, sf::Font &font, string text,
              float x, float y, unsigned size, sf::Color colour) {
    sf::Text t;
    t.setFont(font);
    t.setString(text);
    t.setCharacterSize(size);
    t.setFillColor(colour);
    t.setPosition(x, y);
    window.draw(t);
}

void drawCenteredText(sf::RenderWindow &window, sf::Font &font, string text,
                      float cx, float cy, unsigned size, sf::Color colour) {
    sf::Text t;
    t.setFont(font);
    t.setString(text);
    t.setCharacterSize(size);
    t.setFillColor(colour);
    sf::FloatRect bounds = t.getLocalBounds();
    t.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
    t.setPosition(cx, cy);
    window.draw(t);
}

void drawBoard(sf::RenderWindow &window, char board[][8], int lastRow, int lastCol) {
    sf::RectangleShape boardRect(sf::Vector2f(BOARD_PIXELS, BOARD_PIXELS));
    boardRect.setPosition(MARGIN, TOP);
    boardRect.setFillColor(sf::Color(22, 125, 74));
    window.draw(boardRect);

    for (int i = 0; i <= SIZE; i++) {
        sf::RectangleShape vline(sf::Vector2f(2.f, BOARD_PIXELS));
        vline.setPosition(MARGIN + i * CELL - 1.f, TOP);
        vline.setFillColor(sf::Color(10, 75, 45));
        window.draw(vline);

        sf::RectangleShape hline(sf::Vector2f(BOARD_PIXELS, 2.f));
        hline.setPosition(MARGIN, TOP + i * CELL - 1.f);
        hline.setFillColor(sf::Color(10, 75, 45));
        window.draw(hline);
    }

    if (lastRow >= 0 && lastCol >= 0) {
        sf::RectangleShape highlight(sf::Vector2f(CELL - 6.f, CELL - 6.f));
        highlight.setPosition(MARGIN + lastCol * CELL + 3.f, TOP + lastRow * CELL + 3.f);
        highlight.setFillColor(sf::Color::Transparent);
        highlight.setOutlineThickness(3.f);
        highlight.setOutlineColor(sf::Color(255, 220, 90));
        window.draw(highlight);
    }

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == '.') {
                continue;
            }

            float cx = MARGIN + c * CELL + CELL / 2.f;
            float cy = TOP + r * CELL + CELL / 2.f;

            sf::CircleShape disc(CELL * 0.36f);
            disc.setOrigin(CELL * 0.36f, CELL * 0.36f);
            disc.setPosition(cx, cy);
            if (board[r][c] == 'B') {
                disc.setFillColor(sf::Color(24, 25, 30));
            }
            else {
                disc.setFillColor(sf::Color(245, 247, 250));
            }
            disc.setOutlineThickness(2.f);
            disc.setOutlineColor(sf::Color(0, 0, 0, 120));
            window.draw(disc);
        }
    }
}

void drawValidMoves(sf::RenderWindow &window, char board[][8], char turn) {
    int rows[64];
    int cols[64];
    int n = getValidMoves(board, 8, turn, rows, cols);

    for (int k = 0; k < n; k++) {
        float cx = MARGIN + cols[k] * CELL + CELL / 2.f;
        float cy = TOP + rows[k] * CELL + CELL / 2.f;

        sf::CircleShape marker(CELL * 0.10f);
        marker.setOrigin(CELL * 0.10f, CELL * 0.10f);
        marker.setPosition(cx, cy);
        marker.setFillColor(sf::Color(255, 225, 110, 210));
        window.draw(marker);
    }
}

void drawButton(sf::RenderWindow &window, sf::Font &font, string label,
                float x, float y, float w, float h) {
    sf::RectangleShape box(sf::Vector2f(w, h));
    box.setPosition(x, y);
    box.setFillColor(sf::Color(36, 43, 60));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color(80, 120, 190));
    window.draw(box);

    drawCenteredText(window, font, label, x + w / 2.f, y + h / 2.f, 20, sf::Color(235, 238, 246));
}

void drawMenu(sf::RenderWindow &window, sf::Font &font) {
    drawCenteredText(window, font, "REVERSI", WINDOW_WIDTH / 2.f, 125.f, 48, sf::Color(245, 246, 250));
    drawCenteredText(window, font, "SFML GUI", WINDOW_WIDTH / 2.f, 172.f, 18, sf::Color(160, 220, 235));

    string labels[4] = {"Two Players", "vs Computer - Easy", "vs Computer - Medium", "Quit"};
    for (int i = 0; i < 4; i++) {
        float y = MENU_Y + i * (MENU_H + MENU_GAP);
        drawButton(window, font, labels[i], MENU_X, y, MENU_W, MENU_H);
    }

    drawCenteredText(window, font, "Black moves first. You play Black vs Computer.",
                     WINDOW_WIDTH / 2.f, 560.f, 14, sf::Color(150, 160, 180));
}

int menuButtonAt(float mx, float my) {
    for (int i = 0; i < 4; i++) {
        float y = MENU_Y + i * (MENU_H + MENU_GAP);
        if (mx >= MENU_X && mx <= MENU_X + MENU_W && my >= y && my <= y + MENU_H) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand((unsigned int)time(0));

    unsigned int width = (unsigned int)WINDOW_WIDTH;
    unsigned int height = (unsigned int)WINDOW_HEIGHT;
    sf::RenderWindow window(sf::VideoMode(width, height), "Reversi",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Font font;
    bool hasFont = loadFont(font);

    int screen = 0;
    GameState g;
    startGame(g, false, 1);
    bool gameOver = false;
    int lastRow = -1;
    int lastCol = -1;
    string notice = "";

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                float mx = (float)event.mouseButton.x;
                float my = (float)event.mouseButton.y;

                if (screen == 0) {
                    int choice = menuButtonAt(mx, my);
                    if (choice >= 0 && choice <= 2) {
                        if (choice == 0) {
                            startGame(g, false, 1);
                        }
                        else if (choice == 1) {
                            startGame(g, true, 0);
                        }
                        else {
                            startGame(g, true, 1);
                        }
                        screen = 1;
                        gameOver = false;
                        lastRow = -1;
                        lastCol = -1;
                        notice = "";
                    }
                    else if (choice == 3) {
                        window.close();
                    }
                }
                else {
                    if (!gameOver && !(g.vsComputer && g.turn == g.computerColour)) {
                        if (mx >= MARGIN && mx < MARGIN + BOARD_PIXELS &&
                            my >= TOP && my < TOP + BOARD_PIXELS) {
                            int col = (int)((mx - MARGIN) / CELL);
                            int row = (int)((my - TOP) / CELL);
                            if (isValidMove(g.board, 8, row, col, g.turn)) {
                                makeMove(g.board, 8, row, col, g.turn);
                                lastRow = row;
                                lastCol = col;
                                notice = "";
                                g.turn = switchPlayer(g.turn);
                                char nextPlayer = g.turn;
                                if (settleTurn(g.board, g.turn, gameOver)) {
                                    notice = string(1, nextPlayer) + " has no legal move - passed.";
                                }
                                computerTurn(g, gameOver, lastRow, lastCol, notice);
                            }
                            else {
                                notice = "That square is not a legal move.";
                            }
                        }
                    }
                }
            }
            else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::R && screen == 1) {
                    bool vsComputer = g.vsComputer;
                    int difficulty = g.difficulty;
                    startGame(g, vsComputer, difficulty);
                    gameOver = false;
                    lastRow = -1;
                    lastCol = -1;
                    notice = "";
                }
                else if (event.key.code == sf::Keyboard::Escape && screen == 1) {
                    screen = 0;
                }
            }
        }

        window.clear(sf::Color(24, 27, 36));

        if (screen == 0) {
            if (hasFont) {
                drawMenu(window, font);
            }
        }
        else {
            drawBoard(window, g.board, lastRow, lastCol);
            if (!gameOver) {
                drawValidMoves(window, g.board, g.turn);
            }

            if (hasFont) {
                drawText(window, font, "REVERSI", MARGIN, 12, 26, sf::Color(245, 246, 250));

                string turnText = gameOver ? string("Game over") : string(1, g.turn) + "'s turn";
                drawText(window, font, turnText, MARGIN + 205, 19, 17, sf::Color(160, 220, 235));

                string score = "Black: " + to_string(countDiscs(g.board, 8, 'B'))
                             + "    White: " + to_string(countDiscs(g.board, 8, 'W'));
                drawText(window, font, score, MARGIN, TOP + BOARD_PIXELS + 10, 18, sf::Color(235, 238, 246));

                if (gameOver) {
                    int black = countDiscs(g.board, 8, 'B');
                    int white = countDiscs(g.board, 8, 'W');
                    string result = "Draw";
                    if (black > white) {
                        result = "Black wins!";
                    }
                    else if (white > black) {
                        result = "White wins!";
                    }
                    drawText(window, font, result, MARGIN, TOP + BOARD_PIXELS + 38, 20, sf::Color(255, 220, 90));
                    drawText(window, font, "R: restart   Esc: menu", MARGIN + 240, TOP + BOARD_PIXELS + 41, 13, sf::Color(160, 168, 188));
                }
                else if (notice != "") {
                    drawText(window, font, notice, MARGIN, TOP + BOARD_PIXELS + 40, 14, sf::Color(255, 200, 120));
                }
                else {
                    drawText(window, font, "Click a highlighted square. R: restart, Esc: menu.",
                             MARGIN, TOP + BOARD_PIXELS + 40, 14, sf::Color(150, 160, 180));
                }
            }
        }

        window.display();
    }

    return 0;
}
