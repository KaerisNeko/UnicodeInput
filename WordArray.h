#pragma once

#include <Windows.h>
#include <vector>
#include "Intr/Intr.h"

namespace Warr
{
    class WordArray
    {
    private:
        std::vector<WORD>_arrVec;
        int _curWordValidCnt = 0;

    public:
        void PushBackHalfByte(BYTE b);
        void PopBackWord();
        void Reset();

        Intr::istring ToString();

        WORD* GetArrPt();
        int GetSize();

    };
}