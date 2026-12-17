#include <iostream>
#include <limits>
#include <string>

class TicTacToe {
private:
    char board[3][3];
    int currentPlayer; // 1 for Player 1 ('X'), 2 for Player 2 ('O')

    char getMark(int player) const {
        return (player == 1) ? 'X' : 'O';
    }

    // Converts position 1..9 into (row, col) in 0..2
    void posToCoord(int pos, int& row, int& col) const {
        row = (pos - 1) / 3;
        col = (pos - 1) % 3;
    }

    // Checks if a cell is currently empty (holds '1'..'9')
    bool isCellEmpty(int row, int col) const {
        return board[row][col] != 'X' && board[row][col] != 'O';
    }

    // Checks if the given mark ('X' or 'O') has won
    bool hasWon(char mark) const {
        // Check rows and columns
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) {
                return true;
            }
            if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark) {
                return true;
            }
        }
        // Check diagonals
        if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) {
            return true;
        }
        if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) {
            return true;
        }
        return false;
    }

    // Checks if all cells are occupied ('X' or 'O')
    bool isBoardFull() const {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (isCellEmpty(r, c)) {
                    return false;
                }
            }
        }
        return true;
    }

public:
    TicTacToe() {
        reset();
    }

    void reset() {
        char num = '1';
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                board[r][c] = num++;
            }
        }
        currentPlayer = 1;
    }

    void drawBoard() const {
        std::cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X) - Player 2 (O)\n\n";

        const std::string hBar = " ███████████\n";
        for (int r = 0; r < 3; ++r) {
            std::cout << " " << board[r][0] << " █ "
                      << board[r][1] << " █ "
                      << board[r][2] << "\n";
            if (r < 2) {
                std::cout << hBar;
            }
        }
        std::cout << "\n";
    }

    // Returns true if move was valid and applied, false if invalid
    bool makeMove(int pos) {
        if (pos < 1 || pos > 9) {
            return false;
        }
        int r, c;
        posToCoord(pos, r, c);
        if (!isCellEmpty(r, c)) {
            return false;
        }
        board[r][c] = getMark(currentPlayer);
        return true;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    void play() {
        reset();

        while (true) {
            drawBoard();

            int move = 0;
            bool validInput = false;

            while (!validInput) {
                std::cout << "Player " << currentPlayer << ", 請輸入『1-9』的數字：";
                if (!(std::cin >> move)) {
                    // Clear non-numeric input error state and discard invalid line
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "請重新輸入下一步\n";
                    continue;
                }

                if (!makeMove(move)) {
                    std::cout << "請重新輸入下一步\n";
                } else {
                    validInput = true;
                }
            }

            char currentMark = getMark(currentPlayer);
            if (hasWon(currentMark)) {
                drawBoard();
                std::cout << "==>Player " << currentPlayer << " win\n";
                break;
            }

            if (isBoardFull()) {
                drawBoard();
                std::cout << "==>Game draw\n";
                break;
            }

            switchPlayer();
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
