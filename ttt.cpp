#include <iostream>
#include <limits>

using namespace std;

void showBoard(char board[3][3]) {
    cout << "Крестики-нолики" << endl << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << " " << board[i][j] << " ";
            if (j < 2) cout << "|";
        }
        cout << endl;
        if (i < 2) cout << "---+---+---" << endl;
    }
    cout << endl;
}
void showScore(int scoreX, int scoreO, int draws) {
    cout << "Счёт — X: " << scoreX << " | O: " << scoreO << " | Ничьи: " << draws << endl << endl;
}
void renderScreen(char board[3][3], int scoreX, int scoreO, int draws) {
    system("cls");
    showScore(scoreX, scoreO, draws);
    showBoard(board);
}
bool checkWin(char board[3][3], char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return true;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return true;
    }
    return false;
}
void makeMove(char board[3][3], char currentPlayer) {
    int choice;
    while (true) {
        cout << "Ход игрока " << currentPlayer << ". Введите номер клетки (1-9): ";

        if (!(cin >> choice)) {
            cout << "Ошибка: нужно ввести число от 1 до 9!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice < 1 || choice > 9) {
            cout << "Ошибка: такой клетки нет. Выберите от 1 до 9." << endl;
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "Эта клетка уже занята! Выберите другую." << endl;
            continue;
        }

        board[row][col] = currentPlayer;
        break;
    }
}
int main() {
    setlocale(LC_ALL, "Russian");

    int scoreX = 0;
    int scoreO = 0;
    int draws = 0;
    char startingPlayer = 'X';
    char playAgain;

    do {
        char board[3][3] = {
            {'1', '2', '3'},
            {'4', '5', '6'},
            {'7', '8', '9'}
        };

        char currentPlayer = startingPlayer;
        int moves = 0;

        renderScreen(board, scoreX, scoreO, draws);

        while (moves < 9) {
            makeMove(board, currentPlayer);
            moves++;

            if (checkWin(board, currentPlayer)) {
                if (currentPlayer == 'X') scoreX++;
                else scoreO++;

                renderScreen(board, scoreX, scoreO, draws);
                cout << "Победил игрок " << currentPlayer << "!" << endl;
                break;
            }

            if (moves == 9) {
                draws++;

                renderScreen(board, scoreX, scoreO, draws);
                cout << "Ничья!" << endl;
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            renderScreen(board, scoreX, scoreO, draws);
        }

        startingPlayer = (startingPlayer == 'X') ? 'O' : 'X';

        cout << "Сыграть ещё раз? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    return 0;
}
