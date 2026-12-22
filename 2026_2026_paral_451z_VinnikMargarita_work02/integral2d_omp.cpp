#include <omp.h>
#include "integral2d.h"

// Способ 1: параллелим внешний цикл
double rect2d_omp_outer(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    long long i, j;
    double x, y, sum = 0.0;

    // j объявлена вне параллельной области, поэтому её тоже нужно сделать private:
    // счётчик внутреннего цикла автоматически приватным НЕ становится
#pragma omp parallel for private(j, x, y) reduction(+: sum)
    for (i = 0; i < N; i++)
    {
        x = a1 + i * h1 + h1 / 2.0;
        for (j = 0; j < M; j++)
        {
            y = a2 + j * h2 + h2 / 2.0;
            sum += g(x, y);
        }
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}

// Способ 2: параллелим внутренний цикл (параллельная область создаётся N раз)
double rect2d_omp_inner(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    double sum = 0.0;

    for (long long i = 0; i < N; i++)
    {
        double x = a1 + i * h1 + h1 / 2.0;
        double rowsum = 0.0;
        long long j;

#pragma omp parallel for reduction(+: rowsum)
        for (j = 0; j < M; j++)
        {
            double y = a2 + j * h2 + h2 / 2.0;   // объявлена внутри, значит private
            rowsum += g(x, y);
        }
        sum += rowsum;
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}

// Способ 3: один линеаризованный цикл (аналог collapse(2))
double rect2d_omp_linear(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    long long total = N * M;
    long long k;
    double sum = 0.0;

#pragma omp parallel for reduction(+: sum)
    for (k = 0; k < total; k++)
    {
        long long i = k / M;
        long long j = k % M;
        double x = a1 + i * h1 + h1 / 2.0;
        double y = a2 + j * h2 + h2 / 2.0;
        sum += g(x, y);
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}

// Способ 4: внешний цикл с динамическим распределением итераций (блоки по 8 строк)
double rect2d_omp_dynamic(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    long long i, j;
    double x, y, sum = 0.0;

#pragma omp parallel for private(j, x, y) reduction(+: sum) schedule(dynamic, 8)
    for (i = 0; i < N; i++)
    {
        x = a1 + i * h1 + h1 / 2.0;
        for (j = 0; j < M; j++)
        {
            y = a2 + j * h2 + h2 / 2.0;
            sum += g(x, y);
        }
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}