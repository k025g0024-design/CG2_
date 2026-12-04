#include "StringUtility.h"
#include <Windows.h>

namespace StringUtility
{
    // string → wstring
    std::wstring ConvertString(const std::string& str)
    {
        if (str.empty())
        {
            return std::wstring();
        }

        int size = MultiByteToWideChar(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            nullptr,
            0
        );

        std::wstring result(size - 1, L'\0');

        MultiByteToWideChar(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            result.data(),
            size
        );

        return result;
    }

    // wstring → string
    std::string ConvertString(const std::wstring& str)
    {
        if (str.empty())
        {
            return std::string();
        }

        int size = WideCharToMultiByte(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            nullptr,
            0,
            nullptr,
            nullptr
        );

        std::string result(size - 1, '\0');

        WideCharToMultiByte(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            result.data(),
            size,
            nullptr,
            nullptr
        );

        return result;
    }
}