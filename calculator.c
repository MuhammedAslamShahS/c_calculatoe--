#include <windows.h>
#include <stdio.h>

#define BTN_0 100
#define BTN_1 101
#define BTN_2 102
#define BTN_3 103
#define BTN_4 104
#define BTN_5 105
#define BTN_6 106
#define BTN_7 107
#define BTN_8 108
#define BTN_9 109

#define BTN_ADD 200
#define BTN_SUB 201
#define BTN_MUL 202
#define BTN_DIV 203
#define BTN_EQ  204
#define BTN_CLR 205
#define BTN_DOT 206

HWND hEdit;
double stored = 0;
char op = 0;
int newInput = 1;

void AppendChar(char ch) {
    char buf[256];
    GetWindowText(hEdit, buf, sizeof(buf));

    if (newInput) {
        buf[0] = '\0';
        newInput = 0;
    }

    int len = strlen(buf);
    buf[len] = ch;
    buf[len+1] = '\0';
    SetWindowText(hEdit, buf);
}

double GetValue() {
    char buf[256];
    GetWindowText(hEdit, buf, sizeof(buf));
    return atof(buf);
}

void Compute() {
    double val = GetValue();
    double result = val;

    if (op == '+') result = stored + val;
    else if (op == '-') result = stored - val;
    else if (op == '*') result = stored * val;
    else if (op == '/') result = (val != 0) ? stored / val : 0;

    char out[64];
    sprintf(out, "%.10g", result);
    SetWindowText(hEdit, out);
    newInput = 1;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        hEdit = CreateWindow("EDIT", "0",
            WS_CHILD | WS_VISIBLE | ES_RIGHT | ES_READONLY,
            20, 20, 260, 40,
            hwnd, NULL, NULL, NULL);

        HFONT font = CreateFont(24,0,0,0,FW_BOLD,0,0,0,
            ANSI_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY,DEFAULT_PITCH,"Segoe UI");
        SendMessage(hEdit, WM_SETFONT, (WPARAM)font, TRUE);

        const char* labels[] = {
            "7","8","9","/",
            "4","5","6","*",
            "1","2","3","-",
            "0",".","C","+"
        };

        int ids[] = {
            BTN_7, BTN_8, BTN_9, BTN_DIV,
            BTN_4, BTN_5, BTN_6, BTN_MUL,
            BTN_1, BTN_2, BTN_3, BTN_SUB,
            BTN_0, BTN_DOT, BTN_CLR, BTN_ADD
        };

        int x = 20, y = 80, w = 60, h = 45, gap = 10;
        int k = 0;

        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 4; c++) {
                CreateWindow("BUTTON", labels[k],
                    WS_CHILD | WS_VISIBLE,
                    x + c*(w+gap), y + r*(h+gap),
                    w, h, hwnd, (HMENU)ids[k], NULL, NULL);
                k++;
            }
        }

        CreateWindow("BUTTON", "=",
            WS_CHILD | WS_VISIBLE,
            x + 3*(w+gap), y + 4*(h+gap),
            w, h,
            hwnd, (HMENU)BTN_EQ, NULL, NULL);
        break;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);

        if (id >= BTN_0 && id <= BTN_9) {
            AppendChar('0' + (id - BTN_0));
        } else if (id == BTN_DOT) {
            AppendChar('.');
        } else if (id == BTN_CLR) {
            SetWindowText(hEdit, "0");
            stored = 0;
            op = 0;
            newInput = 1;
        } else if (id == BTN_ADD || id == BTN_SUB || id == BTN_MUL || id == BTN_DIV) {
            stored = GetValue();
            newInput = 1;
            if (id == BTN_ADD) op = '+';
            if (id == BTN_SUB) op = '-';
            if (id == BTN_MUL) op = '*';
            if (id == BTN_DIV) op = '/';
        } else if (id == BTN_EQ) {
            Compute();
        }
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "CCalc";

    RegisterClass(&wc);

    HWND hwnd = CreateWindow("CCalc", "C Calculator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 330, 380,
        NULL, NULL, hInst, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
