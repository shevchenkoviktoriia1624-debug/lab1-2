#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const string FILE_NAME = "students.csv";

// вводить текст; кома заборонена, бо вона розділяє поля у файлі
string inputText(string label)
{
    string text;
    cout << label << ": ";
    getline(cin, text);
    while (cin && (text == "" || text.find(',') != string::npos)) {
        cout << "Порожній рядок і кома не підходять. " << label << ": ";
        getline(cin, text);
    }
    return text;
}

// вводить ціле число в заданих межах
int inputNumber(string label, int min, int max)
{
    int number;
    cout << label << ": ";
    while (!(cin >> number) || number < min || number > max) {
        if (cin.eof()) exit(0);
        cin.clear();                // скидаємо помилку, якщо ввели не число
        cin.ignore(1000, '\n');
        cout << "Введіть число від " << min << " до " << max << ": ";
    }
    cin.ignore(1000, '\n');         // прибираємо Enter після числа
    return number;
}

void print(string name, string surname, int age, bool isStudent)
{
    cout << surname << " " << name << ", " << age << " р., ";
    if (isStudent) cout << "студент\n";
    else cout << "не студент\n";
}

// перевіряє файл під час запуску, а якщо його немає - створює
void checkFile()
{
    ifstream file(FILE_NAME);
    if (file) {
        cout << "Файл " << FILE_NAME << " знайдено.\n";
    } else {
        ofstream newFile(FILE_NAME);
        cout << "Файлу " << FILE_NAME << " не було, створено новий.\n";
    }
}

// нова анкета: ввести, показати, дописати в кінець файлу
void addPerson()
{
    string name = inputText("Ім'я");
    string surname = inputText("Прізвище");
    int age = inputNumber("Вік", 1, 120);
    bool isStudent = inputNumber("Студент (1 - так, 0 - ні)", 0, 1) == 1;

    cout << "\nВи ввели: ";
    print(name, surname, age, isStudent);

    ofstream file(FILE_NAME, ios::app);
    file << name << "," << surname << "," << age << "," << isStudent << "\n";
}

// показує анкети з файлу
// mode: 1 - усі, 2 - з потрібним ім'ям, 3 - тільки студенти
void showPeople(int mode)
{
    string wanted;
    if (mode == 2) wanted = inputText("Кого шукати (ім'я)");

    ifstream file(FILE_NAME);
    string name, surname, age, student;
    int count = 0;
    while (getline(file, name, ',')) {
        getline(file, surname, ',');
        getline(file, age, ',');
        getline(file, student);
        bool isStudent = (student == "1");

        if (mode == 2 && name != wanted) continue;
        if (mode == 3 && !isStudent) continue;

        print(name, surname, stoi(age), isStudent);
        count++;
    }
    cout << "Знайдено анкет: " << count << "\n";
}

int main()
{
    checkFile();
    int choice;
    do {
        cout << "\n1. Нова анкета\n"
             << "2. Усі анкети\n"
             << "3. Пошук за ім'ям\n"
             << "4. Тільки студенти\n"
             << "0. Вихід\n";
        choice = inputNumber("Пункт меню", 0, 4);
        if (choice == 1) addPerson();
        if (choice > 1) showPeople(choice - 1);
    } while (choice != 0);
}
