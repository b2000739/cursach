/*
 * Метод хорд для уравнения sqrt(x) - cos(0.387 x) = 0 на отрезке [0.8; 1].
 * Автор: Боев Леонид.
 *
 * На [0.8; 1] f''(x) < 0 и f(0.8) < 0, поэтому f(a) * f''(a) > 0:
 * закрепляем левый конец a = 0.8, а приближения идут от x = 1.
 *
 */
#include <stdio.h>
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_STEPS 100

double f(double x)
{
    return sqrt(x) - cos(0.387 * x);
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); /* кириллица в консоли Windows */
#endif
    double eps = 0.001;

    /* |x - x*| <= |f(x)| / m, где m = min |f'(x)| на [0.8; 1] >= 0.5.
       Значит, |f(x)| <= eps / 2 гарантирует |x - x*| <= eps. */
    double stop = eps / 2.0;

    double a = 0.8;          /* закреплённый конец */
    double x = 1.0;          /* начальное приближение */
    double fa = f(a);

    if (fa * f(x) > 0.0) {
        fprintf(stderr, "Ошибка: на концах отрезка нет смены знака\n");
        return 2;
    }

    printf("Метод хорд, a = %.1f, x0 = %.1f, eps = %g\n", a, x, eps);
    printf("%4s %12s %14s\n", "шаг", "x", "f(x)");

    int steps = 0;
    while (fabs(f(x)) > stop) {
        if (steps >= MAX_STEPS) {
            fprintf(stderr, "Ошибка: метод не сошёлся за %d шагов\n", MAX_STEPS);
            return 3;
        }
        double fx = f(x);
        x = x - fx * (x - a) / (fx - fa);
        steps++;
        printf("%4d %12.6f %14.6e\n", steps, x, f(x));
    }

    printf("Корень: x = %.6f\n", x);
    printf("Итераций: %d\n", steps);
    return 0;
}
