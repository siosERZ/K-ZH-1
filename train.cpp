#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>   // для настройки кодировки консоли Windows
#endif
using namespace std;

struct TRAIN {
    string destination;   // баратын жердің атауы
    int number;           // пойыз нөмірі
    int hour;             // жөнелту сағаты (0-23)
    int minute;           // жөнелту минуты (0-59)
};

const int N = 8;

int toMinutes(int h, int m) { return h * 60 + m; }

bool validTime(int h, int m) {
    return h >= 0 && h <= 23 && m >= 0 && m <= 59;
}

// Салыстыру критерийі: межелі жер атауы бойынша алфавиттік рет
bool byDestination(const TRAIN& a, const TRAIN& b) {
    return a.destination < b.destination;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// "СС:ММ" форматындағы уақытты оқиды, дұрыс болғанша қайталайды
void readTime(int& h, int& m) {
    while (true) {
        char colon;
        if (cin >> h >> colon >> m && colon == ':' && validTime(h, m))
            return;
        cout << "Қате! Уақытты СС:ММ форматында енгізіңіз (00:00-23:59): ";
        clearInput();
    }
}

void readTrains(TRAIN* t, int n) {
    for (int i = 0; i < n; i++) {
        cout << "Пойыз " << i + 1 << ", межелі жер: ";
        cin >> ws;
        getline(cin, t[i].destination);
        cout << "         нөмірі: ";
        cin >> t[i].number;
        cout << "         жөнелту уақыты (СС:ММ): ";
        readTime(t[i].hour, t[i].minute);
    }
}

// Қосу әдісімен сұрыптау; салыстырғыш функцияға көрсеткіш арқылы беріледі
void insertionSort(TRAIN* t, int n,
                   bool (*before)(const TRAIN&, const TRAIN&)) {
    for (int i = 1; i < n; i++) {
        TRAIN key = t[i];
        int j = i - 1;
        while (j >= 0 && before(key, t[j])) {
            t[j + 1] = t[j];
            j--;
        }
        t[j + 1] = key;
    }
}

void printTrain(const TRAIN& t) {
    cout << left << setw(15) << t.destination << right << setw(5) << t.number
         << "   " << setfill('0') << setw(2) << t.hour << ':'
         << setw(2) << t.minute << setfill(' ') << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // вывод казахских букв
    SetConsoleCP(CP_UTF8);         // ввод
#endif
    TRAIN* trains = new TRAIN[N];          // динамикалық массив
    readTrains(trains, N);

    insertionSort(trains, N, byDestination);

    cout << "\nМежелі жер бойынша алфавиттік тізім:\n";
    for (int i = 0; i < N; i++)
        printTrain(trains[i]);

    int h, m;
    cout << "\nУақытты енгізіңіз (СС:ММ): ";
    readTime(h, m);
    int limit = toMinutes(h, m);

    bool found = false;
    cout << "\n" << setfill('0') << setw(2) << h << ':' << setw(2) << m
         << setfill(' ') << " уақытынан кейін жөнелетін пойыздар:\n";
    for (int i = 0; i < N; i++) {
        if (toMinutes(trains[i].hour, trains[i].minute) > limit) {
            printTrain(trains[i]);
            found = true;
        }
    }
    if (!found)
        cout << "Көрсетілген уақыттан кейін жөнелетін пойыздар жоқ.\n";

    delete[] trains;
    return 0;
}
