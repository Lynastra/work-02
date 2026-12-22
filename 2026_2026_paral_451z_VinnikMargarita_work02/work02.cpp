#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <omp.h>
#include "integral2d.h"
using namespace std;

struct Stat { double avg, mn, mx, value; };

template <class F>
Stat measure(F func, int runs)
{
    Stat s{ 0.0, 1e300, 0.0, 0.0 };
    for (int i = 0; i < runs; i++)
    {
        double t0 = omp_get_wtime();
        s.value = func();
        double t = omp_get_wtime() - t0;
        s.avg += t;
        if (t < s.mn) s.mn = t;
        if (t > s.mx) s.mx = t;
    }
    s.avg /= runs;
    return s;
}

typedef double (*Func2D)(double, double, double, double, long long, long long);
struct Variant { const char* name; Func2D fn; };

int main()
{
    // ---- параметры задачи ----
    const double a1 = 0.0, b1 = 16.0, a2 = 0.0, b2 = 16.0;
    const long long N = 8000, M = 8000;    // шаг 0.002; для шага 0.001 поставьте 16000
    const int runs = 3;
    const double exact = exact_value();

    // volatile: компилятор в Release не должен посчитать результат один раз
    volatile double a1v = a1, b1v = b1, a2v = a2, b2v = b2;
    volatile long long Nv = N, Mv = M;

    // Прогрев процессора
    rect2d_seq(a1v, b1v, a2v, b2v, 1000, 1000);

    int maxThreads = omp_get_max_threads();
    vector<int> threads;
    for (int t = 1; t < maxThreads; t *= 2) threads.push_back(t);
    threads.push_back(maxThreads);

    vector<Variant> variants = {
        { "omp_outer",   rect2d_omp_outer },
        { "omp_inner",   rect2d_omp_inner },
        { "omp_linear",  rect2d_omp_linear },
        { "omp_dynamic", rect2d_omp_dynamic }
    };

    ofstream csv("results.csv");
    csv << "method;threads;avg_s;min_s;max_s;value;abs_error;speedup\n";
    cout << fixed << setprecision(9);
    cout << "exact (series) = " << exact << "\n";
    cout << "task value     = 2.130997\n\n";

    auto report = [&](const char* name, int thr, const Stat& s, double baseTime)
        {
            double speedup = baseTime / s.avg;
            cout << left << setw(12) << name << " thr=" << setw(3) << thr
                << " avg=" << setprecision(4) << s.avg << "s"
                << " min=" << s.mn << " max=" << s.mx
                << " value=" << setprecision(9) << s.value
                << " err=" << scientific << setprecision(2) << fabs(s.value - exact)
                << fixed << setprecision(2) << " speedup=" << speedup << "x\n"
                << setprecision(9);
            csv << name << ";" << thr << ";" << s.avg << ";" << s.mn << ";" << s.mx
                << ";" << s.value << ";" << fabs(s.value - exact) << ";" << speedup << "\n";
        };

    // ---- последовательная версия ----
    Stat ss = measure([&] { return rect2d_seq(a1v, b1v, a2v, b2v, Nv, Mv); }, runs);
    report("seq", 1, ss, ss.avg);
    cout << "\n";

    // ---- параллельные версии ----
    for (const Variant& v : variants)
    {
        for (int thr : threads)
        {
            omp_set_dynamic(0);
            omp_set_num_threads(thr);
            Stat s = measure([&] { return v.fn(a1v, b1v, a2v, b2v, Nv, Mv); }, runs);
            report(v.name, thr, s, ss.avg);
        }
        cout << "\n";
    }

    cout << "Results saved to results.csv\n";
    return 0;
}