#include <iostream>
#include <cmath>
using namespace std;

double e = 0.001;

// Исходное уравнение
double f(double x)
{
    return sqrt(1 - 0.4 * x * x) - asin(x);
}

// Производная
double df(double x)
{
    return -0.4 * x / sqrt(1 - 0.4 * x * x) - 1 / sqrt(1 - x * x);
}

// Функция для итераций
double g(double x)
{
    return sin(sqrt(1 - 0.4 * x * x));
}

// Метод половинного деления
double half(double (*p)(double))
{
    double a = 0;
    double b = 1;
    double x;
    int i = 1;

    while (b - a > e)
    {
        x = (a + b) / 2;

        cout << "x" << i << " = " << x << endl;

        if (p(a) * p(x) < 0)
        {
            b = x;
        }
        else
        {
            a = x;
        }

        i++;
    }

    return x;
}

// Метод Ньютона
double newton(double (*p)(double))
{
    double x = 0.5;
    double x1;
    double d = e + 1;
    int i = 1;

    while (d > e)
    {
        x1 = x - p(x) / df(x);
        d = fabs(x1 - x);

        cout << "x" << i << " = " << x1 << endl;

        x = x1;
        i++;
    }

    return x;
}

// Метод итераций
double iteration(double (*p)(double))
{
    double x = 0.5;
    double x1;
    double d = e + 1;
    int i = 1;

    while (d > e)
    {
        x1 = p(x);
        d = fabs(x1 - x);

        cout << "x" << i << " = " << x1 << endl;

        x = x1;
        i++;
    }

    return x;
}

int main()
{
    cout.precision(8);

    cout << "METHOD OF HALF DIVISION" << endl;
    cout << "Root = " << half(f) << endl;

    cout << "NEWTON METHOD" << endl;
    cout << "Root = " << newton(f) << endl;

    cout << "ITERATION METHOD" << endl;
    cout << "Root = " << iteration(g) << endl;

    cout << "Exact root = 0.7672" << endl;

    return 0;
}