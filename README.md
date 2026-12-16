# Reversi

Console Reversi on an 8x8 board, written in C++.
The GUI is going to be a separate SFML front end built on top of the same console game logic.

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

SFML front end in a separate module, reusing the game logic:

- `drawBoard()` - board and round discs
- `drawValidMoves()` - legal move markers displayed
