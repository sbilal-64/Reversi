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
- `hasMoves()` - pass handling
- `isGameOver()` - neither player can move / board full
- `printWinner()` - winner or draw

### 7. Computer opponent
- `computerMove()` - greedy: most discs flipped, ties broken by the first square in reading order (a1, b1, ... h8)

### 8. Save and load
- `saveGame()` - board, side to move, game mode stored in a txt file
- `loadGame()` - load the save file with validation

### 9. Game modes and menu
- `showMenu()` - two-player or vs computer

### 10. Robustness and demo
- Input validation, help and quit commands, demo game

## GUI (Bonus)

SFML front end in a separate module, reusing the game logic:

- `drawBoard()` - board and round discs
- `drawValidMoves()` - legal move markers displayed
