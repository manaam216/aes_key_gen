#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
#include <stdint.h>
#include <stdio.h>

#define ID_BTN_GEN   1
#define ID_BTN_COPY  2
#define ID_EDIT_KEY  3
#define IDI_APPICON  101

void generate_key(char *out)
{
    uint8_t key[16];
    HCRYPTPROV hProv;

    CryptAcquireContext(&hProv, NULL, NULL,
        PROV_RSA_FULL, CRYPT_VERIFYCONTEXT | CRYPT_SILENT);

    CryptGenRandom(hProv, 16, key);
    CryptReleaseContext(hProv, 0);
    
    char *p = out;
    for (int i = 0; i < 16; i++)
        p += sprintf(p, "%u ", key[i]);
    
    *(p - 1) = '\0'; // remove last space
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static HWND hEdit;

    switch (msg)
    {
    case WM_CREATE:
        CreateWindow("BUTTON", "Generate",
            WS_VISIBLE | WS_CHILD,
            30, 30, 120, 35,
            hWnd, (HMENU)ID_BTN_GEN, NULL, NULL);

        CreateWindow("BUTTON", "Copy",
            WS_VISIBLE | WS_CHILD,
            190, 30, 120, 35,
            hWnd, (HMENU)ID_BTN_COPY, NULL, NULL);

        hEdit = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_READONLY | ES_CENTER | ES_AUTOHSCROLL,
            30, 90, 280, 30,
            hWnd, (HMENU)ID_EDIT_KEY, NULL, NULL);

        CreateWindow(
            "STATIC",
            "Copyright 2026 Gemns",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            30, 140, 280, 20,
            hWnd, NULL, NULL, NULL
        );

        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_BTN_GEN) {
            char buf[64] = {0};
            generate_key(buf);
            SetWindowText(hEdit, buf);
        }
        else if (LOWORD(wParam) == ID_BTN_COPY) {
            char buf[64];
            GetWindowText(hEdit, buf, sizeof(buf));

            OpenClipboard(hWnd);
            EmptyClipboard();
            HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, strlen(buf) + 1);
            memcpy(GlobalLock(hMem), buf, strlen(buf) + 1);
            GlobalUnlock(hMem);
            SetClipboardData(CF_TEXT, hMem);
            CloseClipboard();
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

int WINAPI WinMain(
    HINSTANCE hInst,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    (void)hPrevInstance;
    (void)lpCmdLine;

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "KeyGenWin";
    wc.hIcon = LoadIcon(hInst, MAKEINTRESOURCE(101));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);   

    RegisterClass(&wc);

    HWND hWnd = CreateWindow(
        "KeyGenWin",
        "Gemns Key Generator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        400, 300, 360, 200,
        NULL, NULL, hInst, NULL);
    
        HICON hIcon = LoadIcon(hInst, MAKEINTRESOURCE(101));
        SendMessage(hWnd, WM_SETICON, ICON_BIG,   (LPARAM)hIcon);
        SendMessage(hWnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);


    SendMessage(hWnd, WM_SETICON, ICON_BIG,
        (LPARAM)LoadIcon(hInst, MAKEINTRESOURCE(IDI_APPICON)));
    SendMessage(hWnd, WM_SETICON, ICON_SMALL,
        (LPARAM)LoadIcon(hInst, MAKEINTRESOURCE(IDI_APPICON)));

    ShowWindow(hWnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
