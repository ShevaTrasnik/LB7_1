#include <windows.h>
#include <iostream>

using namespace std;

#define RUN_PROCESS(command)                                      \
{                                                                 \
    STARTUPINFOA si;                                              \
    PROCESS_INFORMATION pi;                                       \
                                                                  \
    ZeroMemory(&si, sizeof(si));                                  \
    si.cb = sizeof(si);                                           \
    ZeroMemory(&pi, sizeof(pi));                                  \
                                                                  \
    CreateProcessA(                                               \
        NULL,                                                     \
        (LPSTR)command,                                           \
        NULL,                                                     \
        NULL,                                                     \
        FALSE,                                                    \
        0,                                                        \
        NULL,                                                     \
        NULL,                                                     \
        &si,                                                      \
        &pi                                                       \
    );                                                            \
                                                                  \
    CloseHandle(pi.hProcess);                                     \
    CloseHandle(pi.hThread);                                      \
}

#define RUN_PROCESS_DELAY(command, delayTime)                     \
{                                                                 \
    Sleep(delayTime);                                             \
                                                                  \
    STARTUPINFOA si;                                              \
    PROCESS_INFORMATION pi;                                       \
                                                                  \
    ZeroMemory(&si, sizeof(si));                                  \
    si.cb = sizeof(si);                                           \
    ZeroMemory(&pi, sizeof(pi));                                  \
                                                                  \
    CreateProcessA(                                               \
        NULL,                                                     \
        (LPSTR)command,                                           \
        NULL,                                                     \
        NULL,                                                     \
        FALSE,                                                    \
        0,                                                        \
        NULL,                                                     \
        NULL,                                                     \
        &si,                                                      \
        &pi                                                       \
    );                                                            \
                                                                  \
    CloseHandle(pi.hProcess);                                     \
    CloseHandle(pi.hThread);                                      \
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "Запуск Блокнота..." << endl;
    RUN_PROCESS("notepad.exe");
    cout << "Через 3 секунди буде запущено калькулятор..." << endl;
    RUN_PROCESS_DELAY("calc.exe", 3000);
    return 0;
}