# Reversi

Console Reversi on an 8x8 board, written in C++.
The GUI is a separate SFML program named `Reversi_GUI.cpp` using the same game logic.
For ease, a pre-compiled .exe file, `Reversi_GUI.exe` has also been added.

## Phase 1 - Foundation

### 1. Board and display
- `initBoard()` - standard starting position
- `displayBoard()` - board with coordinates and disc counts
- `countDiscs()` - count black and white discs that are shown under the board

### 2. Move input and turns
- `parseMove()` - e.g. `"d3"` -> row/col, rejecting invalid input
- `switchPlayer()` - alternate turns between players

### 3. Legal move detection
- `isValidMove()` - scans all 8 directions from an empty square on the board
- `getValidMoves()` - a list of all the legal moves for a player each turn

### 4. Highlighted valid moves
- `printBoard()` - marks legal squares on the board, moves are listed before input

### 5. Placing and flipping
- `makeMove()` - place disc, flip every trapped line at once

## Phase 2 - Completion

### 6. Scoring, pass and end of game
- `countDiscs()` - reused from phase 1, score after each move
- `hasMoves()` - checks if a player has any legal move for pass handling
- `isGameOver()` - neither player can move / board full
- `printWinner()` - winner or draw with final disc count

### 7. Computer opponent
- `computerMove()` - medium: greedy, most discs flipped, ties broken by the first square in reading order (a1, b1, ... h8)
- `randomMove()` - easy: picks a random legal move (bonus difficulty level)
- `GameState` - struct storing the board, turn, game mode, computer side and difficulty

### 8. Save and load
- `saveGame()` - board, side to move, game mode and computer difficulty stored in a txt file
- `loadGame()` - load the save file with validation
- `stripChar()` - helper that removes a trailing carriage return from loaded lines

### 9. Game modes and menu
- `showMenu()` - main menu: two-player, vs computer, load game, help, quit
- `playGame()` - runs a game: board display, pass handling, computer turns, commands and input validation

### 10. Robustness and demo
- `printHelp()` - lists the in-game commands
- `hint` command - shows the move the computer would play and how many discs it flips (bonus)
- Input validation in every move, help and quit commands, demo game

## GUI (Bonus)

- `loadFont()` - finds a usable system font for Windows, Linux or macOS
- `drawBoard()` - board grid, round discs and last-move yellowish outline
- `drawValidMoves()` - yellow legal move markers
- `drawMenu()` / `drawButton()` / `menuButtonAt()` - clickable main menu: two players, vs computer easy, vs computer medium, quit
- `computerTurn()` - runs the computer's turn using the same `randomMove()` (easy) and `computerMove()` (medium) logic as the console version
- `settleTurn()` - pass handling and game-over detection
- Mouse input places discs, `R` restarts the current mode, `Esc` returns to the menu
- Shows turn, score, computer move notice, winner/draw message and pass notice

### Build and run

- **Windows (prebuilt, no setup):** run `Reversi_GUI.exe` directly — it is a standalone executable that needs no DLLs or SFML installation.
- **Windows from source:** install SFML 2.x for your compiler, then run
  `g++ -std=c++17 Reversi_GUI.cpp -o Reversi_GUI.exe -IC:/SFML/include -LC:/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system`
  and make sure SFML's `bin` folder is on `PATH` (or copy its DLLs next to the exe).
