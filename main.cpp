#include <Windows.h>
#include <tchar.h>

#include "UnicodeInputDll.h"
#pragma comment(lib, "UnicodeInputDll.lib")
#include "Intr/Intr.h"
#include "KeybdConvert.h"
#include "WordArray.h"
#include "graph.h"
#include "KeyInput.h"
#include <vector>


#define WndWidth		20
#define WndHeight		60

LRESULT CALLBACK WindowProcess(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    WNDCLASSEX wndclass;
    LPCWSTR szClassName = TEXT("UnicodeInput");
    LPCWSTR szAppName = TEXT("UnicodeInput");
    HWND hwnd;
    MSG msg;

    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = 0;
    wndclass.lpfnWndProc = WindowProcess;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.hInstance = hInstance;
    wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wndclass.hCursor = LoadCursor(NULL, IDC_CROSS);
    wndclass.hbrBackground = (HBRUSH)GetStockObject(LTGRAY_BRUSH);
    wndclass.lpszMenuName = NULL;
    wndclass.lpszClassName = szClassName;
    wndclass.hIconSm = NULL;
    RegisterClassEx(&wndclass);

    hwnd = CreateWindowExW(
        WS_EX_TOPMOST,
        szClassName,
        szAppName,
        WS_POPUP,
        100,
        100,
        WndWidth,
        WndHeight,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    ShowWindow(hwnd, nShowCmd);






    while (GetMessage(&msg, NULL, 0, 0) != 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;

}



LRESULT CALLBACK WindowProcess(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static XFORM WorldTransform = { 0 };
    static PAINTSTRUCT ps;
    static HDC hdc;

    static HFONT hFont = nullptr;

    static Warr::WordArray inputArr;

    static Intr::istring displayArrStr;
    static Intr::istring displayStr;

    switch (uMsg) {
    case WM_CREATE:
    {
        hdc = GetDC(hwnd);

        hFont = CreateFontW(
            20,
            0, 0, 0,
            FW_NORMAL,
            false, false, false,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY,
            DEFAULT_PITCH,
            L"Î¢ÈíÑÅºÚ"
        );

        ReleaseDC(hwnd, hdc);

        InstallHook(hwnd);

        return 0;
    }

    case WM_LBUTTONDOWN:
    {
        SendMessage(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, NULL);
        return 0;
    }

    case WM_CHAR:
    {
        if (wParam == 0x1B)
        {
            SendMessage(hwnd, WM_CLOSE, NULL, NULL);
        }

        return 0;
    }

    case WM_APP:
    {
        if (wParam == VK_ESCAPE)
        {
            displayArrStr = L"Press EnterKey to enable Unicode IME.";
            displayStr = L"";
            UninstallHook();
            inputArr.Reset();
            InvalidateRect(hwnd, nullptr, true);
            int strWidth = GetStrWidth(hwnd, hFont, displayArrStr, displayArrStr.Length());
            SetWindowSize(hwnd, strWidth + 20, 60);
            return 0;
        }
        else if (wParam == VK_RETURN)
        {
            UninstallHook();
            SendStringToClipboard(inputArr.ToString());
            PasteFromClipboard();
            inputArr.Reset();
            Sleep(100);
            InstallHook(hwnd);
        }
        else if (wParam == VK_BACK)
        {
            inputArr.PopBackWord();
        }
        else
        {
            BYTE inputHb = VKToNum(wParam);
            inputArr.PushBackHalfByte(inputHb);
        }
        displayArrStr = ArrayToStr(inputArr.GetArrPt(), inputArr.GetSize());
        displayStr = inputArr.ToString();
        InvalidateRect(hwnd, nullptr, true);
        int strWidth = GetStrWidth(hwnd, hFont, displayArrStr, displayArrStr.Length());
        SetWindowSize(hwnd, strWidth + 20, 60);
        return 0;
    }

    case WM_KEYUP:
    {
        if (wParam == VK_RETURN)
        {
            displayArrStr = L"";
            displayStr = L"";
            InvalidateRect(hwnd, nullptr, true);
            int strWidth = GetStrWidth(hwnd, hFont, displayArrStr, displayArrStr.Length());
            SetWindowSize(hwnd, strWidth + 20, 60);
            InstallHook(hwnd);
        }
        return 0;
    }

    case WM_PAINT:
    {
        SIZE textSize;
        hdc = BeginPaint(hwnd, &ps);

        SelectObject(hdc, hFont);
        TextOutW(hdc, 10, 10, displayArrStr, displayArrStr.Length());
        TextOutW(hdc, 10, 30, displayStr, displayStr.Length());

        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
    {
        DeleteObject(hFont);
        UninstallHook();
        PostQuitMessage(0);
        return 0;
    }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}


