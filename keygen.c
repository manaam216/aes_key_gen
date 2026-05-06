#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#ifndef CALG_SHA_256
#define CALG_SHA_256 0x0000800c
#endif

#define ID_BTN_GEN      1
#define ID_BTN_COPY     2
#define ID_EDIT_KEY     3
#define ID_EDIT_SERIAL  4
#define IDI_APPICON  101

static int parse_serial(const char *text, uint32_t *serial)
{
    char *end = NULL;
    unsigned long value;

    while (*text == ' ' || *text == '\t')
        text++;

    if (*text == '\0')
        return 0;

    errno = 0;
    value = strtoul(text, &end, 0);

    while (end && (*end == ' ' || *end == '\t'))
        end++;

    if (errno != 0 || end == text || (end && *end != '\0') || value > UINT32_MAX)
        return 0;

    *serial = (uint32_t)value;
    return 1;
}

static int generate_key(uint32_t serial, char *out, size_t out_size)
{
    uint8_t key[16];
    uint8_t serial_bytes[4];
    uint8_t hash[32];
    DWORD hash_len = sizeof(hash);
    HCRYPTPROV hProv = 0;
    HCRYPTHASH hHash = 0;

    serial_bytes[0] = (uint8_t)(serial & 0xFF);
    serial_bytes[1] = (uint8_t)((serial >> 8) & 0xFF);
    serial_bytes[2] = (uint8_t)((serial >> 16) & 0xFF);
    serial_bytes[3] = (uint8_t)((serial >> 24) & 0xFF);

    if (!CryptAcquireContext(&hProv, NULL, NULL,
        PROV_RSA_AES, CRYPT_VERIFYCONTEXT | CRYPT_SILENT))
        return 0;

    if (!CryptCreateHash(hProv, CALG_SHA_256, 0, 0, &hHash))
        goto fail;

    if (!CryptHashData(hHash, serial_bytes, sizeof(serial_bytes), 0))
        goto fail;

    if (!CryptGetHashParam(hHash, HP_HASHVAL, hash, &hash_len, 0) || hash_len < sizeof(key))
        goto fail;

    memcpy(key, hash, sizeof(key));
    
    char *p = out;
    size_t remaining = out_size;
    for (int i = 0; i < 16; i++) {
        int written = snprintf(p, remaining, "%u%s", key[i], i == 15 ? "" : " ");
        if (written < 0 || (size_t)written >= remaining)
            goto fail;

        p += written;
        remaining -= (size_t)written;
    }

    CryptDestroyHash(hHash);
    CryptReleaseContext(hProv, 0);
    return 1;

fail:
    if (hHash)
        CryptDestroyHash(hHash);
    if (hProv)
        CryptReleaseContext(hProv, 0);
    return 0;
}

static void set_status(HWND hEdit, const char *text)
{
    SetWindowTextA(hEdit, text);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static HWND hSerialEdit;
    static HWND hKeyEdit;

    switch (msg)
    {
    case WM_CREATE:
        CreateWindow("STATIC", "Serial number (4-byte int)",
            WS_VISIBLE | WS_CHILD,
            30, 25, 280, 18,
            hWnd, NULL, NULL, NULL);

        hSerialEdit = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
            30, 48, 280, 26,
            hWnd, (HMENU)ID_EDIT_SERIAL, NULL, NULL);

        CreateWindow("BUTTON", "Generate",
            WS_VISIBLE | WS_CHILD,
            30, 88, 120, 35,
            hWnd, (HMENU)ID_BTN_GEN, NULL, NULL);

        CreateWindow("BUTTON", "Copy",
            WS_VISIBLE | WS_CHILD,
            190, 88, 120, 35,
            hWnd, (HMENU)ID_BTN_COPY, NULL, NULL);

        hKeyEdit = CreateWindowA("EDIT", "",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_READONLY | ES_CENTER | ES_AUTOHSCROLL,
            30, 145, 280, 30,
            hWnd, (HMENU)ID_EDIT_KEY, NULL, NULL);

        CreateWindow(
            "STATIC",
            "Copyright 2026 Gemns",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            30, 195, 280, 20,
            hWnd, NULL, NULL, NULL
        );

        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_BTN_GEN) {
            char serial_text[64] = {0};
            char key_text[64] = {0};
            uint32_t serial;

            GetWindowTextA(hSerialEdit, serial_text, sizeof(serial_text));

            if (!parse_serial(serial_text, &serial)) {
                set_status(hKeyEdit, "Enter 0 to 4294967295");
                break;
            }

            if (!generate_key(serial, key_text, sizeof(key_text))) {
                set_status(hKeyEdit, "Key generation failed");
                break;
            }

            set_status(hKeyEdit, key_text);
        }
        else if (LOWORD(wParam) == ID_BTN_COPY) {
            char buf[64];
            GetWindowTextA(hKeyEdit, buf, sizeof(buf));

            if (buf[0] == '\0')
                break;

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
        400, 300, 360, 260,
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
