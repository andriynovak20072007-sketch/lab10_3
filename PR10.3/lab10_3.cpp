#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <algorithm>
#include <Windows.h> 
using namespace std;

struct Zodiac {
    string surname;
    string name;
    string zodiacSign;
    int birthday[3]; 
};

int ShowMenu();
void InputZodiacs(Zodiac* arr, int n);
void PrintZodiacs(const Zodiac* arr, int n);
void SortZodiacsBySign(Zodiac* arr, int n);
void PrintZodiacsByMonth(const Zodiac* arr, int n, int month);

bool ReadZodiacsFromFile(Zodiac*& arr, int& n, const string& filename);
bool WriteZodiacsToFile(const Zodiac* arr, int n, const string& filename);
bool IsValidDate(int day, int month, int year);

int main()
{
        SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    Zodiac* arr = nullptr;
    int n = 0;
    int choice;
    do 
    {
        choice = ShowMenu();
        switch (choice) 
        {
        case 1: 
        {
            cout << "Введіть кількість людей: ";
            while (!(cin >> n) || n <= 0)
            {
                cout << "Помилка! Введіть додатне число: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }
            cin.ignore(); 
            arr = new Zodiac[n];
            InputZodiacs(arr, n);
            break;
        }
        case 2:
            PrintZodiacs(arr, n);
            break;
        case 3:
            SortZodiacsBySign(arr, n);
            cout << "Масив впорядковано за знаками Зодіаку.\n";
            break;
        case 4: 
        {
            int month;
            cout << "Введіть номер місяця (1-12): ";
            while (!(cin >> month) || month < 1 || month > 12) 
            {
                cout << "Помилка! Введіть число від 1 до 12: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }
            PrintZodiacsByMonth(arr, n, month);
            break;
        }
        case 5: 
        {
            string filename;
            cin.ignore();
            cout << "Введіть ім'я файлу для зчитування: ";
            getline(cin, filename);
            if (ReadZodiacsFromFile(arr, n, filename))
                cout << "Дані успішно зчитані з файлу.\n";
            else
                cout << "Помилка при зчитуванні файлу.\n";
            break;
        }
        case 6:
        {
            string filename;
            cin.ignore();
            cout << "Введіть ім'я файлу для запису: ";
            getline(cin, filename);
            if (WriteZodiacsToFile(arr, n, filename))
                cout << "Дані успішно записані у файл.\n";
            else
                cout << "Помилка при записі файлу.\n";
            break;
        }
        case 0:
            cout << "Вихід...\n";
            break;
        default:
            cout << "Невірний пункт меню!\n";
        }
    } while (choice != 0);
    delete[] arr;
    return 0;
}

int ShowMenu() 
{
    cout << "\n===== МЕНЮ =====\n";
    cout << "1 - Ввести дані з клавіатури\n";
    cout << "2 - Вивести всі дані\n";
    cout << "3 - Впорядкувати за знаком Зодіаку\n";
    cout << "4 - Пошук людей за місяцем народження\n";
    cout << "5 - Зчитати дані з файлу\n";
    cout << "6 - Записати дані у файл\n";
    cout << "0 - Вихід\n";
    cout << "Ваш вибір: ";
    int ch; cin >> ch;
    return ch;
}

void InputZodiacs(Zodiac* arr, int n) 
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nЛюдина #" << i + 1 << endl;
        cout << "Прізвище: ";
        getline(cin, arr[i].surname);
        cout << "Ім'я: ";
        getline(cin, arr[i].name);
        cout << "Знак Зодіаку: ";
        getline(cin, arr[i].zodiacSign);
        do
        {
            cout << "День народження (день місяць рік): ";
            cin >> arr[i].birthday[0] >> arr[i].birthday[1] >> arr[i].birthday[2];
            if (!IsValidDate(arr[i].birthday[0], arr[i].birthday[1], arr[i].birthday[2]))
                cout << "Невірна дата! Спробуйте ще раз.\n";
        } while (!IsValidDate(arr[i].birthday[0], arr[i].birthday[1], arr[i].birthday[2]));
    }
}

void PrintZodiacs(const Zodiac* arr, int n)
{
    if (n <= 0) {
        cout << "Масив порожній.\n";
        return;
    }

    cout << "\n===================================================\n";
    cout << setw(4) << "№" << " | "
        << setw(12) << "Прізвище" << " | "
        << setw(10) << "Ім'я" << " | "
        << setw(15) << "Знак Зодіаку" << " | "
        << setw(12) << "Дата народження" << endl;
    cout << string(60, '-') << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(4) << i + 1 << " | "
            << setw(12) << arr[i].surname << " | "
            << setw(10) << arr[i].name << " | "
            << setw(15) << arr[i].zodiacSign << " | "
            << setw(2) << setfill('0') << arr[i].birthday[0] << "."
            << setw(2) << setfill('0') << arr[i].birthday[1] << "."
            << setw(4) << setfill('0') << arr[i].birthday[2]
            << setfill(' ') << endl;
    }
}

void SortZodiacsBySign(Zodiac* arr, int n) 
{
    sort(arr, arr + n, [](const Zodiac& a, const Zodiac& b)
        {
        return a.zodiacSign < b.zodiacSign;
        });
}

void PrintZodiacsByMonth(const Zodiac* arr, int n, int month) 
{
    bool found = false;
    for (int i = 0; i < n; i++) 
    {
        if (arr[i].birthday[1] == month) 
        {
            if (!found) 
            {
                cout << "\nЛюди, що народилися у місяці " << month << ":\n";
                found = true;
            }
            cout << arr[i].surname << " " << arr[i].name
                << " (" << arr[i].birthday[0] << "." << arr[i].birthday[1] << "." << arr[i].birthday[2] << ")"
                << endl;
        }
    }
    if (!found)
        cout << "Людей з таким місяцем народження не знайдено.\n";
}

bool ReadZodiacsFromFile(Zodiac*& arr, int& n, const string& filename) 
{
    ifstream fin(filename);
    if (!fin.is_open()) return false;

    fin >> n;
    fin.ignore();
    delete[] arr;
    arr = new Zodiac[n];
    for (int i = 0; i < n; i++) 
    {
        getline(fin, arr[i].surname);
        getline(fin, arr[i].name);
        getline(fin, arr[i].zodiacSign);
        fin >> arr[i].birthday[0] >> arr[i].birthday[1] >> arr[i].birthday[2];
        fin.ignore();
    }
    fin.close();
    return true;
}

bool WriteZodiacsToFile(const Zodiac* arr, int n, const string& filename)
{
    ofstream fout(filename);
    if (!fout.is_open()) return false;
    fout << n << endl;
    for (int i = 0; i < n; i++)
    {
        fout << arr[i].surname << endl;
        fout << arr[i].name << endl;
        fout << arr[i].zodiacSign << endl;
        fout << arr[i].birthday[0] << " " << arr[i].birthday[1] << " " << arr[i].birthday[2] << endl;
    }
    fout.close();
    return true;
}

bool IsValidDate(int day, int month, int year)
{
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    int daysInMonth[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) daysInMonth[2] = 29;
    return day >= 1 && day <= daysInMonth[month];
}