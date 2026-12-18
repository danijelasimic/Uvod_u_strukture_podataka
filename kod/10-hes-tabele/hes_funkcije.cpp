// Hes-funkcije iz glave 10 (odeljak o hes-funkciji):
//   - polinomsko hesiranje niski (isto kao u knjizi),
//   - mnozenje i siftovanje za celobrojne kljuceve,
//   - eksperiment sa raspodelom kljuceva za h(x) = x mod 50 (slika 10-02).

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::uint64_t hes_niske(const std::string& s)
{
    constexpr std::uint64_t p = 2887;
    std::uint64_t h = 0;

    for (unsigned char c : s)
        h = h * p + c;

    return h;
}

// Mnozenje i siftovanje: h(x) = ((a * x) mod 2^64) div 2^(64 - k),
// odnosno k bitova najvece tezine proizvoda a * x. Tabela ima 2^k slotova.
// Mnozenje u tipu std::uint64_t vec se izvodi po modulu 2^64, a deljenje
// sa 2^(64 - k) je pomeranje udesno za 64 - k bitova.
class MnozenjeISiftovanje {
private:
    std::uint64_t a_;
    unsigned k_;

public:
    MnozenjeISiftovanje(unsigned k, std::mt19937_64& generator) : k_(k)
    {
        // a je nasumican neparan broj: najnizi bit se postavlja na 1
        a_ = generator() | 1;
    }

    std::size_t operator()(std::uint64_t x) const
    { return static_cast<std::size_t>((a_ * x) >> (64 - k_)); }

    std::size_t broj_slotova() const { return std::size_t{1} << k_; }
};

// Ispisuje broj kljuceva u svakom slotu, u redovima po deset slotova.
void ispisi_raspodelu(const std::vector<int>& broj_u_slotu)
{
    for (std::size_t i = 0; i < broj_u_slotu.size(); ++i)
        std::cout << broj_u_slotu[i] << (i % 10 == 9 ? "\n" : " ");
    std::cout << "\n\n";
}

int main()
{
    // Tabela iz knjige: hes-vrednosti imena i indeksi za m = 7.
    std::cout << "Polinomsko hesiranje, m = 7:\n";
    for (const char* ime : {"pera", "mika", "ana", "jovana"}) {
        std::uint64_t H = hes_niske(ime);
        std::cout << "  " << ime << ": H = " << H << ", h = " << H % 7 << "\n";
    }

    // Zbir kodova karaktera ne razlikuje anagrame, polinomsko hesiranje ih
    // razlikuje.
    std::cout << "\nana i naa: " << hes_niske("ana") << " i "
              << hes_niske("naa") << "\n";

    // Eksperiment sa slike 10-02: 100 kljuceva u tabeli sa 50 slotova.
    const int m = 50;
    const int n = 100;
    std::mt19937_64 generator(7);
    std::uniform_int_distribution<std::uint64_t> raspodela(0, 999999);

    std::vector<int> nasumicni(m, 0);
    std::vector<int> deljivi_sa_5(m, 0);
    for (int i = 0; i < n; ++i) {
        nasumicni[raspodela(generator) % m]++;
        deljivi_sa_5[(5 * raspodela(generator)) % m]++;
    }

    std::cout << "\nh(x) = x mod 50, nasumicni kljucevi:\n";
    ispisi_raspodelu(nasumicni);
    std::cout << "h(x) = x mod 50, kljucevi deljivi sa 5:\n";
    ispisi_raspodelu(deljivi_sa_5);

    // Isti kljucevi deljivi sa 5, ali sa mnozenjem i siftovanjem
    // u tabelu sa 2^6 = 64 slota: koriste se svi delovi tabele.
    MnozenjeISiftovanje h(6, generator);
    std::vector<int> mnozenje(h.broj_slotova(), 0);
    for (int i = 0; i < n; ++i)
        mnozenje[h(5 * raspodela(generator))]++;

    std::cout << "Mnozenje i siftovanje, 64 slota, kljucevi deljivi sa 5:\n";
    ispisi_raspodelu(mnozenje);

    // JMBG cetiri osobe iz primera u tabeli sa 2^3 = 8 slotova.
    MnozenjeISiftovanje h8(3, generator);
    std::cout << "Mnozenje i siftovanje, 8 slotova:\n";
    for (std::uint64_t jmbg : {2507992710017ULL, 1203985710014ULL,
                               1411001715016ULL, 1309004715016ULL})
        std::cout << "  " << jmbg << " -> " << h8(jmbg) << "\n";

    return 0;
}
