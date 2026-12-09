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

int main() {
    setlocale(LC_ALL, "Russian");

    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    char currentPlayer = 'X';
    int choice;
    int moves = 0;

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
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';

        system("cls");
        showBoard(board);
    }

    return 0;
