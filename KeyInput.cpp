#include "KeyInput.h"

void InputKey(WORD keyCode, BOOL isKeyUp)
{
    INPUT input;

    ZeroMemory(&input, sizeof(INPUT));

    input.type = INPUT_KEYBOARD;

    input.ki.wVk = keyCode;
    if (isKeyUp)
    {
        input.ki.dwFlags = KEYEVENTF_KEYUP;
    }

    SendInput(1, &input, sizeof(INPUT));
}

void CopyToClipboard()
{
    InputKey(VK_CONTROL, false);
    InputKey('A', false);
    InputKey('A', true);
    InputKey('X', false);
    InputKey('X', true);
    InputKey(VK_CONTROL, true);
}

void PasteFromClipboard()
{
    InputKey(VK_CONTROL, false);
    InputKey('V', false);
    InputKey('V', true);
    InputKey(VK_CONTROL, true);
}

int SendStringToClipboard(LPCWSTR szStr)
{
    HRESULT hRes = 0;
    BOOL bRes = 0;

    // Get string length
    SIZE_T bufSize = 0;
    hRes = StringCbLengthW(szStr, STRSAFE_MAX_CCH, &bufSize);

    if (SUCCEEDED(hRes))
    {
        // Alloc mem
        bufSize += sizeof(WCHAR);
        /*LPWSTR lpTextBuf = (LPWSTR)HeapAlloc(
            GetProcessHeap(), HEAP_ZERO_MEMORY, bufSize);*/

        HGLOBAL hglCpy = GlobalAlloc(
            GMEM_MOVEABLE, bufSize
        );

        if (hglCpy)
        {
            // Lock heap. Write mem
            LPWSTR lpTextBuf = (LPWSTR)GlobalLock(hglCpy);
            if (lpTextBuf)
            {
                // Copy to mem
                hRes = StringCbCopyW(lpTextBuf, bufSize, szStr);
                GlobalUnlock(hglCpy);

                if (SUCCEEDED(hRes))
                {
                    // Open clipboard
                    bRes = OpenClipboard(NULL);

                    if (bRes)
                    {
                        // Send data to clipboard
                        EmptyClipboard();
                        SetClipboardData(CF_UNICODETEXT, lpTextBuf);
                        CloseClipboard();

                        return 0;
                    }
                }
            }
            GlobalFree(hglCpy);
            
            // HeapFree(GetProcessHeap(), 0, lpTextBuf);
        }
    }

    return -1;
}

SIZE_T GetStringBufSizeFromClipboard()
{
    HRESULT hRes = 0;
    BOOL bRes = 0;

    // Check availability
    if (IsClipboardFormatAvailable(CF_UNICODETEXT))
    {
        // Open clipboard
        bRes = OpenClipboard(NULL);

        if (bRes)
        {
            // Get string
            LPWSTR lpStr = (LPWSTR)GetClipboardData(CF_UNICODETEXT);

            if (lpStr != NULL)
            {
                // Get length
                SIZE_T bufSize = 0;
                hRes = StringCbLengthW(lpStr, STRSAFE_MAX_CCH, &bufSize);

                if (SUCCEEDED(hRes))
                {
                    bufSize += sizeof(WCHAR);
                    CloseClipboard();
                    return bufSize;
                }
            }
            CloseClipboard();
            return 20;
        }
    }
    return 10;
}

int ReadStringFromClipboard(LPWSTR strBuf, SIZE_T bufSize)
{
    HRESULT hRes = 0;
    BOOL bRes = 0;

    // Check availability
    if (IsClipboardFormatAvailable(CF_UNICODETEXT))
    {
        // Open clipboard
        bRes = OpenClipboard(NULL);

        if (bRes)
        {
            // Get string
            LPWSTR lpStr = (LPWSTR)GetClipboardData(CF_UNICODETEXT);

            if (lpStr != NULL)
            {
                // Copy to buf
                hRes = StringCbCopyW(strBuf, bufSize, lpStr);

                if (SUCCEEDED(hRes))
                {
                    CloseClipboard();
                    return 0;
                }
            }
            CloseClipboard();
        }
    }

    return -1;
}

void ResetClipboard()
{
    OpenClipboard(NULL);
    EmptyClipboard();
    CloseClipboard();
}
