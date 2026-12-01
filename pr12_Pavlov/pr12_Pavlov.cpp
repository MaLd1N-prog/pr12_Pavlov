
#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

struct Process {
    PROCESS_INFORMATION pi;
    string name;
};

Process p[100];
int kol = 0;

void startProcess(string name, string command) {

    if (kol >= 100) {
        cout << "Слишком много процессов!\n";
        return;
    }

    STARTUPINFOA si = {};
    PROCESS_INFORMATION pi = {};

    si.cb = sizeof(si);

    CreateProcessA(NULL, &command[0], NULL, NULL,
        FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi);

    if (pi.hProcess == NULL) {
        cout << "Ошибка запуска!\n";
        return;
    }

    p[kol].pi = pi;
    p[kol].name = name;

    kol++;

    cout << "Процесс запущен!\n";
}


void zadanie(int a, int b) {

    int even, odd;
    int x, digit;
    int count = 0;

    cout << "\nРезультат задания №10:\n";

    for (int i = a; i <= b; i++) {

        x = i;
        even = 0;
        odd = 0;

        if (x < 0)
            x = -x;

        do {
            digit = x % 10;

            if (digit % 2 == 0)
                even++;
            else
                odd++;

            x = x / 10;

        } while (x > 0);

        if (even == odd) {
            cout << i << " ";
            count++;
        }
    }

    cout << "\nКоличество найденных чисел: "
        << count << endl;
}

void startZadanie() {

    int a, b;

    cout << "Введите начало диапазона: ";
    cin >> a;

    cout << "Введите конец диапазона: ";
    cin >> b;

    if (a > b) {
        cout << "Неправильный диапазон!\n";
        return;
    }

    string path;
    char file[MAX_PATH];

    GetModuleFileNameA(NULL, file, MAX_PATH);
    path = file;

    string command = "\"" + path + "\" --zadanie "
        + to_string(a) + " " + to_string(b);

    startProcess("Задание №10", command);
}


void startTaskmgr() {

    char path[MAX_PATH];

    GetSystemDirectoryA(path, MAX_PATH);

    string command = "\"";
    command += path;
    command += "\\taskmgr.exe\"";

    startProcess("taskmgr.exe", command);
}


void startPing() {

    char path[MAX_PATH];

    GetSystemDirectoryA(path, MAX_PATH);

    string address;
    string command;
    int choice, n;

    cout << "\n1. Четыре запроса";
    cout << "\n2. Заданное количество запросов";
    cout << "\n3. Непрерывная проверка";
    cout << "\nВыберите: ";

    cin >> choice;

    cout << "Введите IP-адрес: ";
    cin >> address;

    command = "\"";
    command += path;
    command += "\\ping.exe\" ";

    if (choice == 1) {
        command += address;
    }
    else if (choice == 2) {

        cout << "Введите количество запросов: ";
        cin >> n;

        if (n <= 0) {
            cout << "Неверное количество!\n";
            return;
        }

        command += "-n ";
        command += to_string(n);
        command += " ";
        command += address;
    }
    else if (choice == 3) {
        command += "-t ";
        command += address;
    }
    else {
        cout << "Неверный выбор!\n";
        return;
    }

    startProcess("ping.exe", command);
}

void showProcesses() {

    int working = 0;

    cout << "\nСписок процессов:\n";

    for (int i = 0; i < kol; i++) {

        cout << "\nНомер: " << i + 1;
        cout << "\nНазвание: " << p[i].name;
        cout << "\nID: " << p[i].pi.dwProcessId;

        DWORD result = WaitForSingleObject(
            p[i].pi.hProcess, 0);

        if (result == WAIT_TIMEOUT) {
            cout << "\nСостояние: Работает\n";
            working++;
        }
        else {
            cout << "\nСостояние: Завершён\n";
        }
    }

    cout << "\nВсего процессов: " << kol;
    cout << "\nРаботающих процессов: " << working << endl;
}


void stopProcess() {

    showProcesses();

    if (kol == 0)
        return;

    int number;

    cout << "\nВведите номер процесса: ";
    cin >> number;

    if (number < 1 || number > kol) {
        cout << "Неверный номер!\n";
        return;
    }

    int i = number - 1;

    DWORD result = WaitForSingleObject(
        p[i].pi.hProcess, 0);

    if (result == WAIT_OBJECT_0) {
        cout << "Процесс уже завершён!\n";
        return;
    }

    if (result != WAIT_TIMEOUT) {
        cout << "Ошибка проверки процесса!\n";
        return;
    }

    if (TerminateProcess(p[i].pi.hProcess, 0)) {
        cout << "Процесс завершён!\n";
    }
    else {
        cout << "Ошибка завершения!\n";
    }
}


void closeProcesses() {

    for (int i = 0; i < kol; i++) {
        CloseHandle(p[i].pi.hProcess);
        CloseHandle(p[i].pi.hThread);
    }
}

int main(int argc, char* argv[]) {

    
    if (argc == 4 && string(argv[1]) == "--zadanie") {

        int a = stoi(argv[2]);
        int b = stoi(argv[3]);

        zadanie(a, b);

        system("pause");
        return 0;
    }

    int choice;

    do {

        cout << "\nМЕНЕДЖЕР ПРОЦЕССОВ:\n";
        cout << "1. Запустить taskmgr.exe\n";
        cout << "2. Запустить ping.exe\n";
        cout << "3. Запустить задание №10\n";
        cout << "4. Показать процессы\n";
        cout << "5. Завершить процесс\n";
        cout << "0. Выход\n";

        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {

        case 1:
            startTaskmgr();
            break;

        case 2:
            startPing();
            break;

        case 3:
            startZadanie();
            break;

        case 4:
            showProcesses();
            break;

        case 5:
            stopProcess();
            break;

        case 0:
            cout << "Выход из программы.\n";
            break;

        default:
            cout << "Неверный пункт меню!\n";
        }

    } while (choice != 0);

    closeProcesses();

    return 0;
}
