// Eksperimentalna provera teoreme iz odeljka "AVL stablo i njegova visina":
// isti kljucevi 0, 1, ..., n-1 umecu se u prazno AVL stablo jednom u
// rastucem, a jednom u slucajnom redosledu. Meri se visina stabla i vreme
// izgradnje, a visina se poredi sa granicom 2 log2 n iz teoreme.
//
// Za razliku od programa degenerisano_stablo iz glave 8, ovde n ide do
// milion i vise. Visina ostaje mala, pa je i dubina rekurzije u umetanju
// i destruktoru mala, bez obzira na redosled umetanja.
//
// Prevodjenje:  g++ -std=c++17 -O2 -Wall -Wextra visina_avl.cpp -o visina_avl
#include <chrono>
#include <cmath>
#include <cstdio>
#include <utility>
#include <vector>

#include "avl_stablo.h"

// Jednostavan generator pseudoslucajnih brojeva, isti na svim sistemima.
unsigned seme = 12345;

unsigned slucajan()
{
    seme = seme * 1103515245u + 12345u;
    return seme >> 16;
}

// Fisher-Yates mesanje. Za n vece od 65536 jedan poziv generatora nije
// dovoljan, pa se spajaju dva.
void promesaj(std::vector<int>& a)
{
    for (std::size_t i = a.size(); i > 1; --i) {
        std::size_t broj = (std::size_t{slucajan()} << 16) | slucajan();
        std::swap(a[i - 1], a[broj % i]);
    }
}

struct Rezultat {
    int visina;
    double milisekunde;
};

Rezultat izgradi(const std::vector<int>& kljucevi)
{
    auto pocetak = std::chrono::steady_clock::now();

    AVLStablo<int> stablo;
    for (int x : kljucevi)
        stablo.umetni(x);

    auto kraj = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> trajanje = kraj - pocetak;

    return {stablo.visina(), trajanje.count()};
}

int main()
{
    std::printf("%9s %7s %9s | %9s %9s | %10s %9s\n", "n", "log2 n",
                "2 log2 n", "rastuci h", "ms", "slucajni h", "ms");

    for (int n = 1000; n <= 1024000; n *= 2) {
        std::vector<int> rastuci(n);
        for (int i = 0; i < n; ++i)
            rastuci[i] = i;

        std::vector<int> slucajni = rastuci;
        promesaj(slucajni);

        Rezultat r = izgradi(rastuci);
        Rezultat s = izgradi(slucajni);

        std::printf("%9d %7.1f %9.1f | %9d %9.2f | %10d %9.2f\n", n,
                    std::log2(n), 2 * std::log2(n), r.visina, r.milisekunde,
                    s.visina, s.milisekunde);
    }

    return 0;
}
