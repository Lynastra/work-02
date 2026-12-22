#pragma once
#include <cmath>

const double PI = 3.14159265358979323846;

// Подынтегральная функция без нормировки.
// Множитель 1/((b1-a1)(b2-a2)) применяется один раз в конце.
inline double g(double x, double y)
{
    return std::exp(std::sin(PI * x) * std::cos(PI * y)) + 1.0;
}

// Точное значение интеграла для области [0,16]x[0,16]
double exact_value();

// Метод прямоугольников, N x M ячеек
double rect2d_seq(double a1, double b1, double a2, double b2, long long N, long long M);
double rect2d_omp_outer(double a1, double b1, double a2, double b2, long long N, long long M);
double rect2d_omp_inner(double a1, double b1, double a2, double b2, long long N, long long M);
double rect2d_omp_linear(double a1, double b1, double a2, double b2, long long N, long long M);
double rect2d_omp_dynamic(double a1, double b1, double a2, double b2, long long N, long long M);