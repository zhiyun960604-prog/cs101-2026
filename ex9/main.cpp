#include <array>
#include <iostream>
#include <limits>

using namespace std;

class TicTacToe {
public:
    TicTacToe() {
        resetBoard();
    }

    void resetBoard() {
        for (int i = 0; i < 9; ++i) {
            board_[i] = static_cast<char>('1' + i);
        }
        current_player_ = 1;
    }

    void play() {
        while (true) {
            printBoard();
            int pos = readValidMove();
            applyMove(pos);

            if (checkWin(currentSymbol())) {
                printBoard();
                cout << "==>Player " << current_player_ << " win\n";
                break;
            }

            if (isDraw()) {
                printBoard();
                cout << "==>Game draw\n";
                break;
            }

            switchPlayer();
        }
    }

private:
    array<char, 9> board_{};
    int current_player_ = 1;

    char currentSymbol() const {
        return (current_player_ == 1) ? 'X' : 'O';
    }

    void switchPlayer() {
        current_player_ = (current_player_ == 1) ? 2 : 1;
    }

    void printBoard() const {
        cout << "\n-- Tic Tac Toe --\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 3; ++col) {
                int idx = row * 3 + col;
                cout << "  " << board_[idx] << "  ";
                if (col < 2) {
                    cout << "|";
                }
            }
            cout << "\n";
            if (row < 2) {
                cout << "-----+-----+-----\n";
            }
        }
        cout << "\n";
    }

    bool isValidMove(int pos) const {
        if (pos < 1 || pos > 9) {
            return false;
        }
        char cell = board_[pos - 1];
        return (cell != 'X' && cell != 'O');
    }

    int readValidMove() const {
        int pos = 0;
        while (true) {
            cout << "Player " << current_player_ << "，請輸入「1~9」的數字：";
            if (!(cin >> pos)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "輸入無效，請重新輸入下一步\n";
                continue;
            }
            if (isValidMove(pos)) {
                return pos;
            }
            cout << "輸入無效或該格已被佔用，請重新輸入下一步\n";
        }
    }

    void applyMove(int pos) {
        board_[pos - 1] = currentSymbol();
    }

    bool checkWin(char symbol) const {
        static const int kWinLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
            {0, 4, 8}, {2, 4, 6}
        };
        for (const auto& line : kWinLines) {
            if (board_[line[0]] == symbol &&
                board_[line[1]] == symbol &&
                board_[line[2]] == symbol) {
                return true;
            }
        }
        return false;
    }

    bool isDraw() const {
        for (char cell : board_) {
            if (cell != 'X' && cell != 'O') {
                return false;
            }
        }
        return true;
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
