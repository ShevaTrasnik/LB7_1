#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;
void AnalyzeFile(const string& fileName)
{
    ifstream file(fileName);
    if (!file.is_open())
    {
        cout << "Не вдалося відкрити файл: "
            << fileName << endl;
        return;
    }
    file.seekg(0, ios::end);
    long long size = file.tellg();
    file.seekg(0, ios::beg);
    cout << "\nФайл: " << fileName << endl;
    cout << "Розмір: " << size << " байт" << endl;
    string line;
    int lineCount = 0;
    while (getline(file, line))
    {
        lineCount++;
        cout << "Довжина рядка "
            << lineCount
            << ": "
            << line.length()
            << " символів"
            << endl;
    }
    cout << "Кількість рядків: "
        << lineCount
        << endl;

    file.close();
}
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    AnalyzeFile("D:\\LB7_1\\Files\\file1.txt");
    AnalyzeFile("D:\\LB7_1\\Files\\file2.txt");
    AnalyzeFile("D:\\LB7_1\\Files\\file3.txt");

    return 0;
}