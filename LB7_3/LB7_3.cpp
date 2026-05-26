#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <locale>

using namespace std;
void ShowModules(DWORD processID)
{
    HANDLE hModuleSnap = CreateToolhelp32Snapshot(
        TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32,
        processID
    );
    if (hModuleSnap == INVALID_HANDLE_VALUE)
    {
        wcout << L"    DLL: немає доступу" << endl;
        return;
    }
    MODULEENTRY32 moduleEntry;
    moduleEntry.dwSize = sizeof(MODULEENTRY32);
    int count = 0;
    if (Module32First(hModuleSnap, &moduleEntry))
    {
        do
        {
            wcout << L"    DLL: " << moduleEntry.szModule << endl;
            count++;
            if (count == 3)
            {
                wcout << L"    ..." << endl;
                break;
            }
        } while (Module32Next(hModuleSnap, &moduleEntry));
    }
    CloseHandle(hModuleSnap);
}
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "");
    HANDLE hProcessSnap = CreateToolhelp32Snapshot(
        TH32CS_SNAPPROCESS,
        0
    );
    if (hProcessSnap == INVALID_HANDLE_VALUE)
    {
        wcout << L"Не вдалося отримати список процесів." << endl;
        return 1;
    }
    PROCESSENTRY32 processEntry;
    processEntry.dwSize = sizeof(PROCESSENTRY32);
    if (!Process32First(hProcessSnap, &processEntry))
    {
        wcout << L"Не вдалося отримати перший процес." << endl;
        CloseHandle(hProcessSnap);
        return 1;
    }
    int processCount = 0;
    do
    {
        wcout << L"Процес: " << processEntry.szExeFile << endl;
        wcout << L"ID процесу: " << processEntry.th32ProcessID << endl;
        wcout << L"Кількість потоків: " << processEntry.cntThreads << endl;
        ShowModules(processEntry.th32ProcessID);
        wcout << L"----------------------------------------" << endl;
        processCount++;
        if (processCount == 10)
        {
            break;
        }
    } while (Process32Next(hProcessSnap, &processEntry));
    CloseHandle(hProcessSnap);
    return 0;
}