#include <windows.h>

const int WINDOW_SIZE = 600;
char board[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};
char currentPlayer = 'X';
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT rect;
            GetClientRect(hwnd, &rect);
            int cellW = rect.right / 3;
            int cellH = rect.bottom / 3;

            HPEN pen = CreatePen(PS_SOLID, 3, RGB(50, 50, 50));
            HPEN oldPen = (HPEN)SelectObject(hdc, pen);

            for (int i = 1; i < 3; i++) {
                MoveToEx(hdc, cellW * i, 0, NULL);
                LineTo(hdc, cellW * i, rect.bottom);

                MoveToEx(hdc, 0, cellH * i, NULL);
                LineTo(hdc, rect.right, cellH * i);
            }

            SelectObject(hdc, oldPen);
            DeleteObject(pen);

            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN: {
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
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
                InvalidateRect(hwnd, NULL, TRUE);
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

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}
