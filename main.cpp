#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <limits>
#include <algorithm>

using namespace std;

class SudokuGame {
private:
    vector<vector<int>> board;
    vector<vector<int>> solution; 
    int emptyCells;
    double score;

    bool isSafe(int row, int col, int num) {
        // Check row and column
        for (int i = 0; i < 9; i++) {
            if (board[row][i] == num || board[i][col] == num) {
                return false;
            }
        }
        
        // Check 3x3 sub-grid
        int startRow = row - row % 3;
        int startCol = col - col % 3;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i + startRow][j + startCol] == num) {
                    return false;
                }
            }
        }
        return true;
    }

    bool solveAndFill(int row, int col) {
        if (row == 9) return true;
        if (col == 9) return solveAndFill(row + 1, 0);
        if (board[row][col] != 0) return solveAndFill(row, col + 1);

        for (int num = 1; num <= 9; num++) {
            if (isSafe(row, col, num)) {
                board[row][col] = num;
                if (solveAndFill(row, col + 1)) return true;
                board[row][col] = 0;
            }
        }
        return false; 
    }

    // NEW: Backtracking function to count total valid solutions
    int countSolutions(int row, int col) {
        if (row == 9) return 1; // Reached the end, found 1 valid solution
        if (col == 9) return countSolutions(row + 1, 0);
        if (board[row][col] != 0) return countSolutions(row, col + 1);

        int count = 0;
        for (int num = 1; num <= 9; num++) {
            if (isSafe(row, col, num)) {
                board[row][col] = num;
                count += countSolutions(row, col + 1);
                board[row][col] = 0; // Backtrack
                
                // Optimization: If we already found more than 1 solution, stop searching
                if (count > 1) return count; 
            }
        }
        return count;
    }

    void fillDiagonalBoxes() {
        unsigned seed = chrono::system_clock::now().time_since_epoch().count();
        mt19937 generator(seed);
        
        for (int box = 0; box < 9; box += 3) {
            vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            shuffle(numbers.begin(), numbers.end(), generator);
            
            int numIndex = 0;
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    board[box + i][box + j] = numbers[numIndex];
                    numIndex++;
                }
            }
        }
    }

    // UPDATED: Smart removal to ensure a unique solution exists
    void removeDigits() {
        // Create a list of all 81 cell coordinates
        vector<pair<int, int>> cells;
        for(int i = 0; i < 9; i++) {
            for(int j = 0; j < 9; j++) {
                cells.push_back({i, j});
            }
        }

        // Shuffle the coordinates for random removal
        unsigned seed = chrono::system_clock::now().time_since_epoch().count();
        mt19937 generator(seed);
        shuffle(cells.begin(), cells.end(), generator);

        int cellsRemoved = 0;

        for(auto& cell : cells) {
            if (cellsRemoved >= emptyCells) break; // Reached difficulty target

            int r = cell.first;
            int c = cell.second;

            int backup = board[r][c]; // Store the number
            board[r][c] = 0;          // Temporarily remove it

            // If removing this creates multiple solutions, put it back
            if (countSolutions(0, 0) != 1) {
                board[r][c] = backup; 
            } else {
                // Safe to remove
                cellsRemoved++;
            }
        }
        
        // Update emptyCells to the actual number we successfully removed
        // (Sometimes reaching 55 removals while keeping uniqueness is mathematically impossible)
        emptyCells = cellsRemoved; 
    }

public:
    SudokuGame(int missingDigits) {
        board = vector<vector<int>>(9, vector<int>(9, 0));
        emptyCells = missingDigits;
        score = 0.0;
    }

    void generatePuzzle() {
        fillDiagonalBoxes();
        solveAndFill(0, 0);
        solution = board; // Save the full solution state before punching holes
        removeDigits();
    }

    void printBoard() {
        cout << "\n    1 2 3   4 5 6   7 8 9\n";
        cout << "  +-------+-------+-------+\n";
        for (int i = 0; i < 9; i++) {
            cout << i + 1 << " | ";
            for (int j = 0; j < 9; j++) {
                if (board[i][j] == 0) {
                    cout << ". ";
                } else {
                    cout << board[i][j] << " ";
                }
                if ((j + 1) % 3 == 0) cout << "| ";
            }
            cout << "\n";
            if ((i + 1) % 3 == 0) cout << "  +-------+-------+-------+\n";
        }
    }

    void play() {
        int r, c, val;
        
        while (true) {
            printBoard();
            
            cout << "\n--- Current Score: " << score << " ---\n";
            cout << "Remaining empty cells: " << emptyCells << "\n";
            cout << "Enter row (1-9), column (1-9), and number (1-9).\n";
            cout << "Enter 0 0 0 to quit.\n";
            cout << "> ";
            cin >> r >> c >> val;

            if (r == 0 && c == 0 && val == 0) {
                cout << "Thanks for playing! Final Score: " << score << "\n";
                break;
            }

            r--; c--;

            if (r < 0 || r > 8 || c < 0 || c > 8 || val < 1 || val > 9) {
                cout << "[!] Invalid input. Try again.\n";
                continue;
            }

            if (board[r][c] != 0 && board[r][c] == solution[r][c]) {
                cout << "[!] That is a fixed puzzle cell. You can't change it!\n";
                continue;
            }

            if (solution[r][c] == val) {
                board[r][c] = val;
                emptyCells--;
                score += 1.0;
                cout << "[+] Correct! (+1 point)\n";
                
                if (emptyCells == 0) {
                    printBoard();
                    cout << "\n*** CONGRATULATIONS! YOU SOLVED IT! ***\n";
                    cout << "Final Score: " << score << "\n";
                    break;
                }
            } else {
                score -= 0.5;
                cout << "[-] Incorrect placement. (-0.5 points) Try again.\n";
            }
        }
    }
};

int main() {
    cout << "=== Welcome to C++ Sudoku ===\n";
    cout << "Select Difficulty:\n";
    cout << "1. Easy (~30 missing numbers)\n";
    cout << "2. Medium (~45 missing numbers)\n";
    cout << "3. Hard (~55 missing numbers)\n";
    
    int choice = 0;
    int missingDigits = 45; 
    
    while (true) {
        cout << "> ";
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter 1, 2, or 3.\n";
            continue;
        }
        
        if (choice == 1) {
            missingDigits = 30;
            break;
        } else if (choice == 2) {
            missingDigits = 45;
            break;
        } else if (choice == 3) {
            missingDigits = 55;
            break;
        } else {
            cout << "Invalid choice. Please enter 1, 2, or 3.\n";
        }
    }

    cout << "\nGenerating unique puzzle... Please wait.\n";
    
    SudokuGame game(missingDigits); 
    game.generatePuzzle();
    game.play();

    return 0;
}