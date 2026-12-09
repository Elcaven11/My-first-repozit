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

int main() {
    setlocale(LC_ALL, "Russian");

    char playAgain;

    do {
        char board[3][3] = {
            {'1', '2', '3'},
            {'4', '5', '6'},
            {'7', '8', '9'}
        };

        char currentPlayer = 'X';
        int choice;
        int moves = 0;

        system("cls");
        showBoard(board);

        while (moves < 9) {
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
            moves++;

            if (checkWin(board, currentPlayer)) {
                system("cls");
                showBoard(board);
                cout << "Победил игрок " << currentPlayer << "!" << endl;
                break;
            }

            if (moves == 9) {
                system("cls");
                showBoard(board);
                cout << "Ничья!" << endl;
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';

            system("cls");
            showBoard(board);
        }

        cout << "Сыграть ещё раз? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    return 0;
}
