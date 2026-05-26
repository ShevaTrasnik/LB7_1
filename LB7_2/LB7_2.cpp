#include <windows.h>
#include <iostream>
#include <fstream>
#include <direct.h>

using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    _mkdir("D:\\LB7_1");  
    ofstream file1("D:\\LB7_1\\Files\\file1.txt");
    file1 << "Перший рядок файлу 1" << endl;
    file1 << "Другий рядок файлу 1" << endl;
    file1 << "Третій рядок файлу 1" << endl;
    file1.close();
    ofstream file2("D:\\LB7_1\\Files\\file2.txt");
    file2 << "Перший рядок файлу 2" << endl;
    file2 << "Другий рядок файлу 2" << endl;
    file2.close();
    ofstream file3("D:\\LB7_1\\Files\\file3.txt");
    file3 << "Рядок номер один" << endl;
    file3 << "Рядок номер два" << endl;
    file3 << "Рядок номер три" << endl;
    file3 << "Рядок номер чотири" << endl;
    file3.close();
    cout << "Файли успішно створені." << endl;
    ShellExecuteA(
        NULL,
        "open",
        "Files\\file1.txt",
        NULL,
        NULL,
        SW_SHOW
    );

    return 0;
}