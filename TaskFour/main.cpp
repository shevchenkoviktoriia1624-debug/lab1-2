#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int COUNT = 5;        // кількість слів
const int LENGTH = 8;       // місце під одне слово
const int MAX_ERRORS = 7;   // дозволено помилок

// матриця символів: рядок - це слово, 0 позначає його кінець
const char WORDS[COUNT][LENGTH] = {"phone", "tea", "summer", "cloud", "star"};

int main()
{
    srand(time(0));                       // різне слово під час кожного запуску
    int w = rand() % COUNT;               // номер загаданого слова

    bool open[LENGTH] = {};               // які літери вже відкрито
    int left = 0;                         // скільки літер ще закрито
    while (WORDS[w][left] != 0) left++;   // спочатку закриті всі
    const int size = left;

    int errors = 0;
    while (left > 0 && errors < MAX_ERRORS) {
        cout << "\nСлово: ";
        for (int i = 0; i < size; i++) {
            if (open[i]) cout << WORDS[w][i];
            else cout << '*';
        }
        cout << "   Помилок: " << errors << " з " << MAX_ERRORS << "\n";

        char letter;
        int position;
        cout << "Літера: ";
        cin >> letter;
        cout << "Позиція (0-" << size - 1 << "): ";
        cin >> position;

        if (cin.eof()) return 0;
        if (!cin || position < 0 || position >= size) {
            cout << "Такої позиції немає.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        } else if (open[position]) {
            cout << "Цю літеру вже відкрито.\n";
        } else if (WORDS[w][position] == letter) {
            open[position] = true;
            left--;
            cout << "Так!\n";
        } else {
            errors++;
            cout << "Ні.\n";
        }
    }

    if (left == 0) cout << "\nПеремога! ";
    else cout << "\nСпроби закінчились. ";
    cout << "Слово: " << WORDS[w] << "\n";
}
