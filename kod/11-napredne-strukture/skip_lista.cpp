// Skip-lista: uredjeni skup elemenata tipa T.
//
// Glava 11, odeljak o skip-listi. Funkcije sadrzi i umetni_sa_visinom
// odgovaraju listinzima iz knjige; ovde su dodati konstruktor, destruktor,
// brisanje i ispis po nivoima.
//
// Prevodjenje:  g++ -std=c++17 -Wall -Wextra -pedantic skip_lista.cpp -o skip_lista

#include <cmath>
#include <cstddef>
#include <iostream>
#include <random>
#include <vector>

template <typename T>
class SkipLista {
    static constexpr int max_visina = 32;

    struct Cvor {
        T podatak;
        std::vector<Cvor*> sledeci;
    };

    Cvor* pocetak_;
    int visina_ = 1;
    std::size_t velicina_ = 0;
    std::mt19937 generator_{std::random_device{}()};

    int slucajna_visina();

public:
    SkipLista();
    ~SkipLista();

    SkipLista(const SkipLista&) = delete;
    SkipLista& operator=(const SkipLista&) = delete;

    bool sadrzi(const T& x) const;
    bool umetni(const T& x);
    bool obrisi(const T& x);

    // Umetanje sa zadatom visinom novog cvora. Sluzi za primere u kojima
    // lista treba da izgleda tacno kao na slikama iz knjige.
    bool umetni_sa_visinom(const T& x, int h);

    std::size_t velicina() const { return velicina_; }
    int visina() const { return visina_; }
    void ispisi_po_nivoima(std::ostream& izlaz) const;
};

// Pocetni cvor ne nosi element skupa, ali ima polje podatak,
// pa tip T mora imati podrazumevani konstruktor.
template <typename T>
SkipLista<T>::SkipLista()
    : pocetak_(new Cvor{T{}, std::vector<Cvor*>(max_visina, nullptr)})
{
}

template <typename T>
SkipLista<T>::~SkipLista()
{
    // Na nivou 0 nalaze se svi cvorovi, pa je dovoljno proci kroz njega.
    Cvor* tekuci = pocetak_;
    while (tekuci != nullptr) {
        Cvor* sledeci = tekuci->sledeci[0];
        delete tekuci;
        tekuci = sledeci;
    }
}

template <typename T>
int SkipLista<T>::slucajna_visina()
{
    std::bernoulli_distribution novcic(0.5);
    int h = 1;
    while (h < max_visina && novcic(generator_))
        ++h;
    return h;
}

template <typename T>
bool SkipLista<T>::sadrzi(const T& x) const
{
    const Cvor* tekuci = pocetak_;

    for (int nivo = visina_ - 1; nivo >= 0; --nivo)
        while (tekuci->sledeci[nivo] != nullptr &&
               tekuci->sledeci[nivo]->podatak < x)
            tekuci = tekuci->sledeci[nivo];

    const Cvor* kandidat = tekuci->sledeci[0];
    return kandidat != nullptr && !(x < kandidat->podatak);
}

template <typename T>
bool SkipLista<T>::umetni(const T& x)
{
    return umetni_sa_visinom(x, slucajna_visina());
}

template <typename T>
bool SkipLista<T>::umetni_sa_visinom(const T& x, int h)
{
    std::vector<Cvor*> prethodni(max_visina, pocetak_);
    Cvor* tekuci = pocetak_;
    for (int nivo = visina_ - 1; nivo >= 0; --nivo) {
        while (tekuci->sledeci[nivo] != nullptr &&
               tekuci->sledeci[nivo]->podatak < x)
            tekuci = tekuci->sledeci[nivo];
        prethodni[nivo] = tekuci;
    }

    Cvor* kandidat = tekuci->sledeci[0];
    if (kandidat != nullptr && !(x < kandidat->podatak))
        return false;

    if (h > visina_)
        visina_ = h;

    Cvor* novi = new Cvor{x, std::vector<Cvor*>(h, nullptr)};
    for (int nivo = 0; nivo < h; ++nivo) {
        novi->sledeci[nivo] = prethodni[nivo]->sledeci[nivo];
        prethodni[nivo]->sledeci[nivo] = novi;
    }
    ++velicina_;
    return true;
}

template <typename T>
bool SkipLista<T>::obrisi(const T& x)
{
    std::vector<Cvor*> prethodni(max_visina, pocetak_);
    Cvor* tekuci = pocetak_;
    for (int nivo = visina_ - 1; nivo >= 0; --nivo) {
        while (tekuci->sledeci[nivo] != nullptr &&
               tekuci->sledeci[nivo]->podatak < x)
            tekuci = tekuci->sledeci[nivo];
        prethodni[nivo] = tekuci;
    }

    Cvor* cilj = tekuci->sledeci[0];
    if (cilj == nullptr || x < cilj->podatak)
        return false;

    for (std::size_t nivo = 0; nivo < cilj->sledeci.size(); ++nivo)
        prethodni[nivo]->sledeci[nivo] = cilj->sledeci[nivo];
    delete cilj;

    // Najvisi nivoi su mozda ostali prazni.
    while (visina_ > 1 && pocetak_->sledeci[visina_ - 1] == nullptr)
        --visina_;

    --velicina_;
    return true;
}

template <typename T>
void SkipLista<T>::ispisi_po_nivoima(std::ostream& izlaz) const
{
    for (int nivo = visina_ - 1; nivo >= 0; --nivo) {
        izlaz << "nivo " << nivo << ":";
        for (const Cvor* c = pocetak_->sledeci[nivo]; c != nullptr; c = c->sledeci[nivo])
            izlaz << ' ' << c->podatak;
        izlaz << '\n';
    }
}

int main()
{
    // Lista sa slike 11-02: podatak i visina cvora.
    SkipLista<int> lista;
    int podaci[] = {3, 6, 7, 9, 12, 19, 21, 25, 26};
    int visine[] = {1, 4, 1, 2, 1, 2, 1, 3, 1};
    for (int i = 0; i < 9; ++i)
        lista.umetni_sa_visinom(podaci[i], visine[i]);

    std::cout << "Lista sa slike 11-02:\n";
    lista.ispisi_po_nivoima(std::cout);

    std::cout << std::boolalpha;
    std::cout << "sadrzi(12): " << lista.sadrzi(12) << '\n';
    std::cout << "sadrzi(17): " << lista.sadrzi(17) << '\n';

    lista.umetni_sa_visinom(17, 2);
    std::cout << "\nPosle umetanja 17 visine 2 (slika 11-03):\n";
    lista.ispisi_po_nivoima(std::cout);

    lista.obrisi(6);
    std::cout << "\nPosle brisanja 6 (visina liste je sada "
              << lista.visina() << "):\n";
    lista.ispisi_po_nivoima(std::cout);

    // Slucajne visine: visina liste raste otprilike kao log2 n.
    SkipLista<int> velika;
    std::mt19937 generator(2026);
    std::uniform_int_distribution<int> raspodela(0, 1000000000);
    const int n = 100000;
    while (velika.velicina() < static_cast<std::size_t>(n))
        velika.umetni(raspodela(generator));

    std::cout << "\nSkip-lista sa " << velika.velicina() << " slucajnih elemenata: visina "
              << velika.visina() << ", log2 n = " << std::log2(n) << '\n';

    return 0;
}
