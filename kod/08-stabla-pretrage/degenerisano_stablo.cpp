// Eksperimentalna provera iz odeljka "Slozenost i degenerisano stablo":
// isti kljucevi 0, 1, ..., n-1 umecu se u prazno stablo jednom u rastucem,
// a jednom u slucajnom redosledu. Meri se visina stabla i vreme izgradnje.
//
// Pri rastucem redosledu stablo je lanac visine n-1, a izgradnja traje
// kvadratno: kada se n udvostruci, vreme raste oko cetiri puta. Pri
// slucajnom redosledu visina ostaje mali umnozak od log2 n.
//
// Umetanje, visina i destruktor su rekurzivni, pa je dubina rekurzije za
// lanac jednaka n. Zato je najveci n ovde 32000; sa milion kljuceva u
// rastucem redosledu program bi se srusio zbog prekoracenja steka.
//
// Prevodjenje:  g++ -std=c++17 -O2 -Wall -Wextra degenerisano_stablo.cpp -o degenerisano_stablo
#include <chrono>
#include <cmath>
#include <cstdio>
#include <utility>
#include <vector>

#include "stablo_pretrage.h"

// Jednostavan generator pseudoslucajnih brojeva, isti na svim sistemima.
unsigned seme = 12345;

unsigned slucajan()
{
    seme = seme * 1103515245u + 12345u;
    return seme >> 16;
}

// Fisher-Yates mesanje.
void promesaj(std::vector<int>& a)
{
    for (std::size_t i = a.size(); i > 1; --i) {
        std::size_t j = slucajan() % i;
        std::swap(a[i - 1], a[j]);
    }
}

struct Rezultat {
    int visina;
    double milisekunde;
};

Rezultat izgradi(const std::vector<int>& kljucevi)
{
    auto pocetak = std::chrono::steady_clock::now();

    StabloPretrage<int> stablo;
    for (int x : kljucevi)
        stablo.umetni(x);

    auto kraj = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> trajanje = kraj - pocetak;

    return {stablo.visina(), trajanje.count()};
}

int main()
{
    std::printf("%8s %8s | %10s %10s | %10s %10s\n", "n", "log2 n",
                "rastuci h", "ms", "slucajni h", "ms");

    for (int n = 1000; n <= 32000; n *= 2) {
        std::vector<int> rastuci(n);
        for (int i = 0; i < n; ++i)
            rastuci[i] = i;

        std::vector<int> slucajni = rastuci;
        promesaj(slucajni);

        Rezultat r = izgradi(rastuci);
        Rezultat s = izgradi(slucajni);

        std::printf("%8d %8.1f | %10d %10.2f | %10d %10.2f\n", n,
                    std::log2(n), r.visina, r.milisekunde,
                    s.visina, s.milisekunde);
    }

    return 0;
}
