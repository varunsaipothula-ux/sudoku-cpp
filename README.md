# C++ Console Sudoku
  
A fully playable, interactive console-based Sudoku puzzle generator and game written in C++.

## Steps to Use:-  

### Requirements: 
-> git  
-> Latest version C++ compiler , (this program has been tested on g++ only)   

### Linux and MacOS

Type the following commands on your terminal (without the '$')  
```bash
$git clone [https://github.com/varunsaipothula-ux/sudoku-cpp.git$](https://github.com/varunsaipothula-ux/sudoku-cpp.git$) cd sudoku-cpp
$ g++ main.cpp -o sudoku
```
Now you are good to go! To run => enter ```bash./sudoku``` from anywhere in the terminal inside the project directory.

### Gameplay Previews


1. **Difficulty Selection**<br>
<img src="menu.png" alt="Difficulty Selection" width="600">

2. **Active Gameplay**<br>
<img src="gameplay.png" alt="Active Gameplay" width="600">

3. **Correct Placement (+1 Point)**<br>
<img src="correct_placement.png" alt="Correct Placement" width="600">

4. **Incorrect Placement (-0.5 Points)**<br>
<img src="incorrect_placement.png" alt="Incorrect Placement" width="600">

5. **Invalid Input Handling**<br>
<img src="Invalid_inp.png" alt="Invalid Input" width="600">

6. **Victory Screen**<br>
<img src="win.png" alt="Victory Screen" width="600">

### Working of Puzzle Generation:




**Step 1: Diagonal Seeding** 

   => The three diagonal 3x3 sub-grids are completely independent of each other.

   => The algorithm fills these first with randomized numbers (1-9) to create a unique starting state.

   => We shuffle the list containing numbers 1-9 using C++ std::mt19937 (Mersenne Twister) to ensure high-quality randomness.

   => This ensures every time the program is run, the initial game seed is entirely different.

**Step 2: Backtracking Solver** 

 => After the diagonal boxes are filled, an empty grid remains.
 
 => A recursive backtracking algorithm traverses the rest of the board.
 
 => It attempts to place valid numbers in empty cells, stepping backward to undo choices if it encounters a mathematical dead end.
 
 => This continues until a fully solved, valid 9x9 Sudoku grid is successfully formed in memory.

**Step 3: Creating a Unique Puzzle (Hole-Punching)**

Estimating difficulty and creating the puzzle relies on mathematically "poking holes" in the solved board.

We map the difficulty directly to the target number of empty cells left for the player to solve:

   - Easy: ~30 empty cells
   - Medium: ~45 empty cells
   - Hard: ~55 empty cells

**Ensuring a Unique Solution:** To ensure the game is fair and doesn't force the player to guess blindly, the algorithm does not just randomly delete numbers.

   - It picks a random cell and temporarily removes its value (setting it to 0).

   - It runs a secondary backtracking simulation on the board to count how many valid solutions exist.

   - If removing that number creates more than 1 valid solution, it puts the number back to prevent breaking the puzzle's logic.

   - If exactly 1 valid solution remains, the number is permanently removed.

The original solved grid is kept in a separate memory matrix. This allows the game to instantly validate user inputs (Row, Column, Value) in O(1) time.

Scoring System:

    => The player earns +1.0 point for correct, logical deductions.

    => The player is penalized -0.5 points for incorrect placements.
