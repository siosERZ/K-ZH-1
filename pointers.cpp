#include <iostream>
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>   // для настройки кодировки консоли Windows
#endif
using namespace std;

// ---- Түрлендіру функциялары: int (*)(int) ----
int square(int x)   { return x * x; }
int opposite(int x) { return -x; }
int twice(int x)    { return 2 * x; }

// ---- Салыстыру функциялары: bool (*)(int, int) ----
bool ascending(int a, int b)  { return a < b; }
bool descending(int a, int b) { return a > b; }

// ---- Калькулятор амалдары: double (*)(double, double) ----
double add(double a, double b)    { return a + b; }
double sub(double a, double b)    { return a - b; }
double mul(double a, double b)    { return a * b; }
double divide(double a, double b) { return a / b; }

// Әр элементке f функциясын қолданады
void applyToAll(int* arr, int n, int (*f)(int)) {
    for (int i = 0; i < n; i++)
        arr[i] = f(arr[i]);
}

// before(a, b) шарты ақиқат болса, a элементі b-дан бұрын тұруы тиіс
void bubbleSort(int* arr, int n, bool (*before)(int, int)) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (before(arr[j + 1], arr[j])) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
}

void printArray(const int* arr, int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << ' ';
    cout << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // вывод казахских букв
    SetConsoleCP(CP_UTF8);         // ввод
#endif
    srand(static_cast<unsigned>(time(nullptr)));

    int n;
    cout << "Массив өлшемі n = ";
    cin >> n;
    if (n <= 0) {
        cout << "Қате: n > 0 болуы тиіс" << endl;
        return 1;
    }

    int* a = new int[n];                       // динамикалық жад
    for (int i = 0; i < n; i++)
        a[i] = rand() % 21 - 10;               // [-10; 10]
    cout << "Бастапқы массив: ";
    printArray(a, n);

    // 1) Түрлендіру: көрсеткіштер массиві
    int (*transforms[3])(int) = { square, opposite, twice };
    cout << "Түрлендіру (0 - квадрат, 1 - таңба, 2 - екі еселеу): ";
    int k;
    cin >> k;
    if (k < 0 || k > 2) {
        cout << "Қате таңдау" << endl;
        delete[] a;
        return 1;
    }
    applyToAll(a, n, transforms[k]);
    cout << "Түрлендіруден кейін: ";
    printArray(a, n);

    // 2) Сұрыптау: салыстырғышты таңдау
    bool (*order)(int, int) = ascending;
    cout << "Сұрыптау (1 - өсу, 2 - кему): ";
    int s;
    cin >> s;
    if (s == 2) order = descending;
    bubbleSort(a, n, order);
    cout << "Сұрыпталған массив: ";
    printArray(a, n);

    // 3) Калькулятор
    double (*ops[4])(double, double) = { add, sub, mul, divide };
    const char symbols[4] = { '+', '-', '*', '/' };
    double x, y;
    int op;
    cout << "x, y және амал (0:+  1:-  2:*  3:/): ";
    cin >> x >> y >> op;
    if (op < 0 || op > 3)
        cout << "Белгісіз амал" << endl;
    else if (op == 3 && y == 0)
        cout << "Нөлге бөлуге болмайды" << endl;
    else
        cout << x << ' ' << symbols[op] << ' ' << y
             << " = " << ops[op](x, y) << endl;

    delete[] a;                                // жадты босату
    a = nullptr;
    return 0;
}
