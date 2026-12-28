#include "mymath.h"
#include <limits>

const double NOT_NUMBER = std::numeric_limits<double>::quiet_NaN();
const double INF = std::numeric_limits<double>::infinity();

double myAbs(double x)
{
    return x < 0 ? -x : x;
}

// найбільше ціле, не більше за x
double myFloor(double x)
{
    if (!(myAbs(x) < 9e15)) return x;   // такі великі числа вже цілі
    long long whole = (long long) x;    // дробова частина відкидається
    if (whole > x) whole--;             // для від'ємних: -2.5 -> -2 -> -3
    return whole;
}

// найменше ціле, не менше за x
double myCeil(double x)
{
    return -myFloor(-x);
}

// метод Ньютона: щоразу беремо середнє між r та x / r
double mySqrt(double x)
{
    if (x < 0) return NOT_NUMBER;
    if (x == 0 || x == INF) return x;
    double r = x > 1 ? x : 1;
    while (true) {
        double next = (r + x / r) / 2;
        if (next >= r) return r;        // наближення перестало зменшуватись
        r = next;
    }
}

// ряд Тейлора: x - x^3/3! + x^5/5! - ...
double mySin(double x)
{
    x = x - 2 * MY_PI * myFloor(x / (2 * MY_PI) + 0.5);   // зводимо до [-pi; pi]
    double term = x, sum = x;
    for (int n = 1; n <= 14; n++) {
        term = -term * x * x / ((2 * n) * (2 * n + 1));
        sum += term;
    }
    return sum;
}

double myCos(double x)
{
    return mySin(x + MY_PI / 2);
}

// e^x = 2^k * e^r, де r мале, тому ряд для e^r сходиться швидко
double myExp(double x)
{
    if (x > 709.7) return INF;
    if (x < -745) return 0;
    int k = (int) myFloor(x / MY_LN2 + 0.5);
    double r = x - k * MY_LN2;
    double term = 1, sum = 1;
    for (int n = 1; n <= 14; n++) {
        term = term * r / n;
        sum += term;
    }
    for (; k > 0; k--) sum *= 2;
    for (; k < 0; k++) sum /= 2;
    return sum;
}

// ln x = k * ln 2 + ln m, а ln m рахуємо рядом 2 * (y + y^3/3 + y^5/5 + ...)
double myLog(double x)
{
    if (x < 0) return NOT_NUMBER;
    if (x == 0) return -INF;
    if (x == INF) return INF;
    int k = 0;
    while (x > 1.5) { x /= 2; k++; }
    while (x < 0.75) { x *= 2; k--; }
    double y = (x - 1) / (x + 1);
    double power = y, sum = 0;
    for (int n = 1; n <= 23; n += 2) {
        sum += power / n;
        power *= y * y;
    }
    return k * MY_LN2 + 2 * sum;
}

double myLog10(double x)
{
    return myLog(x) / MY_LN10;
}

double myPow(double base, double power)
{
    if (power == myFloor(power) && myAbs(power) <= 1000) {   // цілий степінь
        double result = 1;
        for (int i = 0; i < myAbs(power); i++) result *= base;
        return power < 0 ? 1 / result : result;
    }
    if (base < 0) return NOT_NUMBER;
    if (base == 0) return power > 0 ? 0 : INF;
    return myExp(power * myLog(base));   // a^b = e^(b * ln a)
}
