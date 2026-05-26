#include <windows.h>
#include <iostream>
using namespace std;
void RunProcess(const char* command, DWORD priority)
{
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    BOOL result = CreateProcessA(
        NULL,
        (LPSTR)command,
        NULL,
        NULL,
        FALSE,
        priority,
        NULL,
        NULL,
        &si,
        &pi
    );
    if (!result)
    {
        cout << "Не вдалося запустити програму: " << command << endl;
        cout << "Код помилки: " << GetLastError() << endl;
        return;
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "Запуск програми створення файлів..." << endl;
    RunProcess(
        "D:\\LB7_1\\x64\\Debug\\LB7_2.exe",
        NORMAL_PRIORITY_CLASS
    );
    cout << "Програма створення файлів завершена." << endl;
    cout << "Запуск програми аналізу файлів з нижчим пріоритетом..." << endl;
    RunProcess(
        "D:\\LB7_1\\x64\\Debug\\LB7_2_2.exe",
        BELOW_NORMAL_PRIORITY_CLASS
    );
    cout << "Програма аналізу файлів завершена." << endl;
    return 0;
}