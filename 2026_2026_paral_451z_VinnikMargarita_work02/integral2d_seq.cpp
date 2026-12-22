#include "integral2d.h"

// Область кратна периоду (2) по обеим осям, поэтому среднее значение
// e^(sin(pi x) cos(pi y)) = sum_k (2k)! / (16^k (k!)^4).
// Каждый следующий член получается из предыдущего умножением на (2k-1)/(8k^3).
double exact_value()
{
    double term = 1.0, s = 1.0;
    for (int k = 1; k < 20; k++)
    {
        term *= (2.0 * k - 1.0) / (8.0 * k * k * k);
        s += term;
    }
    return 1.0 + s;   // +1 из условия
}

double rect2d_seq(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    double sum = 0.0;

    for (long long i = 0; i < N; i++)
    {
        double x = a1 + i * h1 + h1 / 2.0;
        for (long long j = 0; j < M; j++)
        {
            double y = a2 + j * h2 + h2 / 2.0;
            sum += g(x, y);
        }
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}