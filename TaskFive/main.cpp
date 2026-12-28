#include "mymath.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <iostream>
using namespace std;

const int REPEATS = 1000000;   // скільки разів викликати функцію для заміру

typedef double (*Function)(double);   // функція з одним аргументом

double myPow25(double x) { return myPow(x, 2.5); }
double stdPow25(double x) { return pow(x, 2.5); }

// один рядок таблиці: наш результат, стандартний і різниця
void compare(const char* name, double x, Function mine, Function standard)
{
    double a = mine(x), b = standard(x);
    printf("%-8s %8.2f %16.10f %16.10f %10.1e\n", name, x, a, b, fabs(a - b));
}

// середній час одного виклику в наносекундах
double measure(Function function)
{
    volatile double sum = 0;   // volatile не дає компілятору викинути цикл
    auto start = chrono::steady_clock::now();
    for (int i = 1; i <= REPEATS; i++) sum = sum + function(i * 0.001);
    chrono::duration<double, nano> time = chrono::steady_clock::now() - start;
    return time.count() / REPEATS;
}

void speed(const char* name, Function mine, Function standard)
{
    double a = measure(mine), b = measure(standard);
    printf("%-8s %10.1f %10.1f\n", name, a, b);
}

int main()
{
    cout << "ТОЧНІСТЬ\n";
    printf("%-8s %8s %16s %16s %10s\n", "func", "x", "mymath", "cmath", "diff");
    compare("sin", 1, mySin, sin);
    compare("sin", 100, mySin, sin);
    compare("cos", 1, myCos, cos);
    compare("log", 10, myLog, log);
    compare("log10", 1000, myLog10, log10);
    compare("exp", 2, myExp, exp);
    compare("sqrt", 2, mySqrt, sqrt);
    compare("pow 2.5", 3, myPow25, stdPow25);
    compare("ceil", -2.5, myCeil, ceil);
    compare("floor", -2.5, myFloor, floor);

    cout << "\nШВИДКІСТЬ, наносекунд на один виклик\n";
    printf("%-8s %10s %10s\n", "func", "mymath", "cmath");
    speed("sin", mySin, sin);
    speed("cos", myCos, cos);
    speed("log", myLog, log);
    speed("log10", myLog10, log10);
    speed("exp", myExp, exp);
    speed("sqrt", mySqrt, sqrt);
    speed("pow 2.5", myPow25, stdPow25);
    speed("ceil", myCeil, ceil);
    speed("floor", myFloor, floor);

    double x;
    cout << "\nВведіть число для перевірки: ";
    if (cin >> x) {
        cout << "sin = " << mySin(x) << ", cos = " << myCos(x) << ", sqrt = " << mySqrt(x)
             << ", ln = " << myLog(x) << ", floor = " << myFloor(x) << ", ceil = " << myCeil(x) << "\n";
    }
}
