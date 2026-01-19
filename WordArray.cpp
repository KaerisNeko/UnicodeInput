#include "WordArray.h"

namespace Warr
{
    void WordArray::PushBackHalfByte(BYTE b)
    {
        if (_curWordValidCnt == 0)
        {
            _arrVec.push_back(b);
        }
        else
        {
            WORD& curWord = _arrVec[_arrVec.size() - 1];
            curWord <<= 4;
            curWord += b;
        }

        if (++_curWordValidCnt >= 4)
        {
            _curWordValidCnt = 0;
        }
    }

    void WordArray::PopBackWord()
    {
        if (_arrVec.size() <= 0)
        {
            return;
        }
        _arrVec.pop_back();
        _curWordValidCnt = 0;
    }

    void WordArray::Reset()
    {
        _arrVec.clear();
        _curWordValidCnt = 0;
    }

    Intr::istring WordArray::ToString()
    {
        Intr::istring str;
        _arrVec.push_back((WORD)L'\0');
        str = (LPCWSTR)_arrVec.data();
        _arrVec.pop_back();
        return str;
    }

    WORD* WordArray::GetArrPt()
    {
        return _arrVec.data();
    }

    int WordArray::GetSize()
    {
        return _arrVec.size();
    }
}