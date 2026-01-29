#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <shlobj.h>
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int main()
{
    FreeConsole();

    system("taskkill /F /IM Telegram.exe");

    const wchar_t* AppData = _wgetenv(L"APPDATA");
    const wchar_t* userprofile = _wgetenv(L"USERPROFILE");

    if (!AppData || !userprofile) {
        return 1;
    }

    fs::path src = fs::path(AppData) / L"Telegram Desktop" / L"tdata";
    fs::path dst = fs::path(userprofile) / L"Desktop" / L"tdata";   

    try
    {
        fs::create_directories(dst);

        fs::copy(src, dst,
            fs::copy_options::recursive |
            fs::copy_options::overwrite_existing);

        // можно MessageBoxW(0, L"Копирование завершено", L"Успех", MB_ICONINFORMATION);
    }

    catch (const fs::filesystem_error& e)
    {
        return 1;
    }

    catch (const std::exception& e)
    {
        MessageBoxA(0, e.what(), "Неизвестная ошибка", MB_ICONERROR);
        return 1;
    }

    return 0;
}
