#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

// Прототипы подынтегральных функций
double f1(double x);
double f2(double x);

// Прототип функции вычисления интеграла
double Integral(double (*f)(double), double a, double b, int n);

int main() {
    const int N = 10; // Количество отрезков разбиения

    printf("========================================\n");
    printf("Numerical Integration using Simpson's Rule\n");
    printf("Number of segments: N = %d\n", N);
    printf("========================================\n\n");

    // Вычисление первого интеграла
    printf("Integral 1:\n");
    printf("∫ from -2 to 1 of dx / sqrt(5 - x^3)\n");
    double result1 = Integral(f1, -2.0, 1.0, N);
    printf("Result: I1 = %.6f\n\n", result1);

    // Вычисление второго интеграла
    printf("Integral 2:\n");
    printf("∫ from -1 to 3 of dx / (3*x^2 - 2*x + 4)\n");
    double result2 = Integral(f2, -1.0, 3.0, N);
    printf("Result: I2 = %.6f\n\n", result2);

    printf("========================================\n");
    printf("All calculations completed.\n");
    printf("========================================\n");

    return 0;
}

// Функция вычисления интеграла методом парабол (Симпсона)
// f - указатель на подынтегральную функцию
// a, b - пределы интегрирования
// n - количество отрезков (должно быть четным для метода Симпсона)
double Integral(double (*f)(double), double a, double b, int n) {
    // Для метода Симпсона n должно быть четным
    if (n % 2 != 0) {
        n++; // Делаем четным
        printf("Warning: Number of segments adjusted to %d (must be even for Simpson's rule)\n", n);
    }

    double h = (b - a) / n; // Шаг интегрирования
    double sum = 0.0;

    printf("Integration interval: [%.2f, %.2f]\n", a, b);
    printf("Step size: h = %.6f\n", h);

    // Формула Симпсона:
    // ∫f(x)dx ≈ (h/3) * [f(x0) + f(xn) + 4*(f(x1)+f(x3)+...+f(x_{n-1})) + 2*(f(x2)+f(x4)+...+f(x_{n-2}))]

    // Сумма значений в начальной и конечной точках
    sum = f(a) + f(b);

    // Сумма значений в нечетных точках (умножается на 4)
    for (int i = 1; i < n; i += 2) {
        double x = a + i * h;
        double fx = f(x);
        sum += 4 * fx;
    }

    // Сумма значений в четных точках (умножается на 2)
    for (int i = 2; i < n; i += 2) {
        double x = a + i * h;
        double fx = f(x);
        sum += 2 * fx;
    }

    return (h / 3.0) * sum;
}

// Первая подынтегральная функция: f(x) = 1 / sqrt(5 - x^3)
double f1(double x) {
    double denominator = 5.0 - x * x * x;

    // Проверка на корректность (выражение под корнем должно быть положительным)
    if (denominator <= 0) {
        printf("Warning: f1(%.2f) - invalid argument for sqrt\n", x);
        return 0.0; // Возвращаем 0 для некорректных точек
    }

    return 1.0 / sqrt(denominator);
}

// Вторая подынтегральная функция: f(x) = 1 / (3*x^2 - 2*x + 4)
double f2(double x) {
    double denominator = 3.0 * x * x - 2.0 * x + 4.0;

    // Проверка, что знаменатель не равен нулю
    if (fabs(denominator) < 1e-12) {
        printf("Warning: f2(%.2f) - division by zero\n", x);
        return 0.0; // Возвращаем 0 для некорректных точек
    }

    return 1.0 / denominator;
}