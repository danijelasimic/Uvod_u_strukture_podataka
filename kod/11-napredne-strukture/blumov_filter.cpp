// Blumov filter: provera pripadnosti skupu sa mogucim lazno pozitivnim
// odgovorima.
//
// Glava 11, odeljak o Blumovom filteru. Duzina niza bitova m i broj
// hes-funkcija k racunaju se iz ocekivanog broja elemenata n i zeljene
// verovatnoce greske p, po formulama iz knjige. Hes-funkcije h_0, ..., h_{k-1}
// dobijaju se dvostrukim hesiranjem: h_i(x) = (g1(x) + i * g2(x)) mod m.
//
// Prevodjenje:  g++ -std=c++17 -Wall -Wextra -pedantic blumov_filter.cpp -o blumov_filter

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <random>
#include <vector>

template <typename T>
class BlumovFilter {
    std::vector<bool> bitovi_;
    std::size_t k_;

    // std::hash za cele brojeve cesto vraca sam broj, pa se rezultat dodatno
    // mesa (postupak splitmix64). Detalji mesanja nisu bitni za knjigu.
    static std::uint64_t promesaj(std::uint64_t h)
    {
        h += 0x9e3779b97f4a7c15ULL;
        h = (h ^ (h >> 30)) * 0xbf58476d1ce4e5b9ULL;
        h = (h ^ (h >> 27)) * 0x94d049bb133111ebULL;
        return h ^ (h >> 31);
    }

    std::size_t indeks(const T& x, std::size_t i) const
    {
        std::uint64_t g1 = promesaj(std::hash<T>{}(x));
        std::uint64_t g2 = promesaj(g1) | 1;  // neparan, dakle razlicit od nule
        return (g1 + i * g2) % bitovi_.size();
    }

public:
    // n: ocekivani broj elemenata, p: zeljena verovatnoca lazno pozitivnog odgovora.
    BlumovFilter(std::size_t n, double p)
    {
        const double ln2 = std::log(2.0);
        std::size_t m = static_cast<std::size_t>(std::ceil(-(n * std::log(p)) / (ln2 * ln2)));
        bitovi_.assign(m, false);
        k_ = static_cast<std::size_t>(std::round(static_cast<double>(m) / n * ln2));
        if (k_ == 0)
            k_ = 1;
    }

    void umetni(const T& x)
    {
        for (std::size_t i = 0; i < k_; ++i)
            bitovi_[indeks(x, i)] = true;
    }

    // false: x sigurno nije u skupu; true: x je mozda u skupu.
    bool mozda_sadrzi(const T& x) const
    {
        for (std::size_t i = 0; i < k_; ++i)
            if (!bitovi_[indeks(x, i)])
                return false;
        return true;
    }

    std::size_t broj_bitova() const { return bitovi_.size(); }
    std::size_t broj_hes_funkcija() const { return k_; }
};

int main()
{
    const std::size_t n = 100000;
    const double p = 0.01;

    BlumovFilter<long long> filter(n, p);
    std::cout << "n = " << n << ", p = " << p << ": m = " << filter.broj_bitova()
              << " bitova (" << static_cast<double>(filter.broj_bitova()) / n
              << " po elementu), k = " << filter.broj_hes_funkcija() << "\n";

    // U filter se umecu parni brojevi, a proveravaju neparni, koji sigurno
    // nisu umetnuti. Svaki pozitivan odgovor za neparan broj je lazno pozitivan.
    std::mt19937_64 generator(2026);
    std::uniform_int_distribution<long long> raspodela(0, 1000000000000LL);

    std::vector<long long> umetnuti;
    for (std::size_t i = 0; i < n; ++i) {
        long long x = 2 * raspodela(generator);
        umetnuti.push_back(x);
        filter.umetni(x);
    }

    std::size_t lazno_negativnih = 0;
    for (long long x : umetnuti)
        if (!filter.mozda_sadrzi(x))
            ++lazno_negativnih;

    const std::size_t broj_provera = 1000000;
    std::size_t lazno_pozitivnih = 0;
    for (std::size_t i = 0; i < broj_provera; ++i)
        if (filter.mozda_sadrzi(2 * raspodela(generator) + 1))
            ++lazno_pozitivnih;

    std::cout << "lazno negativnih: " << lazno_negativnih << " (uvek 0)\n";
    std::cout << "lazno pozitivnih: " << lazno_pozitivnih << " od " << broj_provera
              << ", tj. " << 100.0 * lazno_pozitivnih / broj_provera << " %\n";

    // Previse umetnutih elemenata: greska brzo raste.
    for (std::size_t i = 0; i < 2 * n; ++i)
        filter.umetni(2 * raspodela(generator));
    lazno_pozitivnih = 0;
    for (std::size_t i = 0; i < broj_provera; ++i)
        if (filter.mozda_sadrzi(2 * raspodela(generator) + 1))
            ++lazno_pozitivnih;
    std::cout << "posle umetanja jos " << 2 * n << " elemenata: "
              << 100.0 * lazno_pozitivnih / broj_provera << " % lazno pozitivnih\n";

    return 0;
}
