#include <windows.h>
#include <string>

const int WINDOW_SIZE = 600;

char board[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};
char currentPlayer = 'X';
int moves = 0;
bool gameOver = false;
int scoreX = 0;
int scoreO = 0;
int draws = 0;
bool hasWinLine = false;
int winStartRow = 0, winStartCol = 0;
int winEndRow = 0, winEndCol = 0;
bool checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            hasWinLine = true;
            winStartRow = i; winStartCol = 0;
            winEndRow = i; winEndCol = 2;
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            hasWinLine = true;
            winStartRow = 0; winStartCol = i;
            winEndRow = 2; winEndCol = i;
            return true;
        }
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        hasWinLine = true;
        winStartRow = 0; winStartCol = 0;
        winEndRow = 2; winEndCol = 2;
        return true;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        hasWinLine = true;
        winStartRow = 0; winStartCol = 2;
        winEndRow = 2; winEndCol = 0;
        return true;
    }
    return false;
}
void updateWindowTitle(HWND hwnd) {
    std::wstring title = L"Крестики-нолики | Ход: ";
    title += (currentPlayer == 'X') ? L"X" : L"O";
    title += L" | Счёт X: " + std::to_wstring(scoreX)
           + L" — O: " + std::to_wstring(scoreO)
           + L" | Ничьи: " + std::to_wstring(draws);
    SetWindowTextW(hwnd, title.c_str());
}
void resetGame(HWND hwnd) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            board[row][col] = ' ';
           
        }
    }
    currentPlayer = 'X';
    moves = 0;
    gameOver = false;
    hasWinLine = false;
    InvalidateRect(hwnd, NULL, TRUE);
    updateWindowTitle(hwnd);
}
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT rect;
            GetClientRect(hwnd, &rect);
            int cellW = rect.right / 3;
            int cellH = rect.bottom / 3;

            HPEN gridPen = CreatePen(PS_SOLID, 3, RGB(50, 50, 50));
            HPEN oldPen = (HPEN)SelectObject(hdc, gridPen);

            for (int i = 1; i < 3; i++) {
                MoveToEx(hdc, cellW * i, 0, NULL);
                LineTo(hdc, cellW * i, rect.bottom);

                MoveToEx(hdc, 0, cellH * i, NULL);
                LineTo(hdc, rect.right, cellH * i);
            }

            SelectObject(hdc, oldPen);
            DeleteObject(gridPen);

            HPEN xPen = CreatePen(PS_SOLID, 6, RGB(220, 50, 50));
            HPEN oPen = CreatePen(PS_SOLID, 6, RGB(50, 100, 220));
            HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

            int padX = cellW / 5;
            int padY = cellH / 5;

            for (int row = 0; row < 3; row++) {
                for (int col = 0; col < 3; col++) {
                    int left = col * cellW + padX;
                    int top = row * cellH + padY;
                    int right = (col + 1) * cellW - padX;
                    int bottom = (row + 1) * cellH - padY;

                    if (board[row][col] == 'X') {
                        SelectObject(hdc, xPen);
                        MoveToEx(hdc, left, top, NULL);
                        LineTo(hdc, right, bottom);
                        MoveToEx(hdc, right, top, NULL);
                        LineTo(hdc, left, bottom);
                    } else if (board[row][col] == 'O') {
                        SelectObject(hdc, oPen);
                        Ellipse(hdc, left, top, right, bottom);
                    }
                }
            }

            SelectObject(hdc, oldPen);
            SelectObject(hdc, oldBrush);
            DeleteObject(xPen);
            DeleteObject(oPen);
            if (hasWinLine) {
                HPEN winPen = CreatePen(PS_SOLID, 10, RGB(40, 180, 70));
                SelectObject(hdc, winPen);

                int x1 = winStartCol * cellW + cellW / 2;
                int y1 = winStartRow * cellH + cellH / 2;
                int x2 = winEndCol * cellW + cellW / 2;
                int y2 = winEndRow * cellH + cellH / 2;

                MoveToEx(hdc, x1, y1, NULL);
                LineTo(hdc, x2, y2);

                SelectObject(hdc, oldPen);
                DeleteObject(winPen);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
       case WM_LBUTTONDOWN: {
            if (gameOver) return 0;

            int x = LOWORD(lParam);
            int y = HIWORD(lParam);

            RECT rect;
            GetClientRect(hwnd, &rect);
            int cellW = rect.right / 3;
            int cellH = rect.bottom / 3;

            if (cellW == 0 || cellH == 0) return 0;

            int col = x / cellW;
            int row = y / cellH;

            if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == ' ') {
                board[row][col] = currentPlayer;
                moves++;

                bool won = checkWin(currentPlayer);

                InvalidateRect(hwnd, NULL, TRUE);
                UpdateWindow(hwnd);

                if (won) {
                    gameOver = true;
                    if (currentPlayer == 'X') scoreX++;
                    else scoreO++;
                    updateWindowTitle(hwnd);

                    const wchar_t* msg = (currentPlayer == 'X')
                        ? L"Победил игрок X!\nСыграть ещё раз?"
                        : L"Победил игрок O!\nСыграть ещё раз?";
                    if (MessageBoxW(hwnd, msg, L"Конец игры", MB_YESNO | MB_ICONINFORMATION) == IDYES) {
                        resetGame(hwnd);
                    }
                } else if (moves == 9) {
                    gameOver = true;
                    draws++;
                    updateWindowTitle(hwnd);

                    if (MessageBoxW(hwnd, L"Ничья!\nСыграть ещё раз?", L"Конец игры", MB_YESNO | MB_ICONINFORMATION) == IDYES) {
                        resetGame(hwnd);
                    }
                } else {
                    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
                    updateWindowTitle(hwnd);
                }
            }
            return 0;
        }
            return 0;
        }
        case WM_KEYDOWN: {
            if (wParam == 'R') {
                resetGame(hwnd);
            }
            return 0;
        }
        
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int main() {
    HINSTANCE hInstance = GetModuleHandle(NULL);
    const wchar_t CLASS_NAME[] = L"TicTacToeWindowClass";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.style = CS_HREDRAW | CS_VREDRAW;

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Крестики-нолики",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, WINDOW_SIZE, WINDOW_SIZE,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, SW_SHOW);
    updateWindowTitle(hwnd);

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}
