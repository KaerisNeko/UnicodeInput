#pragma once

#include <Windows.h>
#include <strsafe.h>

void InputKey(WORD keyCode, BOOL isKeyUp);

void CopyToClipboard();

void PasteFromClipboard();



int SendStringToClipboard(LPCWSTR szStr);

SIZE_T GetStringBufSizeFromClipboard();

int ReadStringFromClipboard(LPWSTR strBuf, SIZE_T bufSize);



void ResetClipboard();
