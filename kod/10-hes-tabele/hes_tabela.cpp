// Hes-tabela sa odvojenim ulancavanjem (glava 10, odeljci o ulancavanju
// i prosirivanju). Klasa je ista kao u knjizi, uz funkciju ispisi koja
// sluzi samo za prikaz lanaca.

#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>

template <typename K, typename V>
class HesTabela {
private:
    struct Cvor {
        K kljuc;
        V vrednost;
        Cvor* sledeci;
    };

    Cvor** slotovi_;
    std::size_t broj_slotova_;
    std::size_t velicina_ = 0;

    std::size_t indeks(const K& kljuc) const
    { return std::hash<K>{}(kljuc) % broj_slotova_; }

    void prosiri();

public:
    explicit HesTabela(std::size_t m = 7) : broj_slotova_(m)
    {
        assert(m > 0);
        slotovi_ = new Cvor*[m]{};
    }

    ~HesTabela()
    {
        for (std::size_t i = 0; i < broj_slotova_; ++i) {
            Cvor* p = slotovi_[i];
            while (p != nullptr) {
                Cvor* sledeci = p->sledeci;
                delete p;
                p = sledeci;
            }
        }
        delete[] slotovi_;
    }

    HesTabela(const HesTabela&) = delete;
    HesTabela& operator=(const HesTabela&) = delete;

    V* pronadji(const K& kljuc);
    void umetni(const K& kljuc, const V& vrednost);
    bool obrisi(const K& kljuc);
    std::size_t velicina() const { return velicina_; }
    bool prazna() const { return velicina_ == 0; }
    std::size_t broj_slotova() const { return broj_slotova_; }

    void ispisi() const;
};

template <typename K, typename V>
V* HesTabela<K, V>::pronadji(const K& kljuc)
{
    Cvor* p = slotovi_[indeks(kljuc)];

    while (p != nullptr && !(p->kljuc == kljuc))
        p = p->sledeci;

    return p == nullptr ? nullptr : &p->vrednost;
}

template <typename K, typename V>
void HesTabela<K, V>::umetni(const K& kljuc, const V& vrednost)
{
    std::size_t i = indeks(kljuc);

    for (Cvor* p = slotovi_[i]; p != nullptr; p = p->sledeci) {
        if (p->kljuc == kljuc) {
            p->vrednost = vrednost;
            return;
        }
    }

    // najveci dozvoljeni faktor opterecenja je 1
    if (velicina_ == broj_slotova_) {
        prosiri();
        i = indeks(kljuc);
    }

    slotovi_[i] = new Cvor{kljuc, vrednost, slotovi_[i]};
    ++velicina_;
}

template <typename K, typename V>
bool HesTabela<K, V>::obrisi(const K& kljuc)
{
    std::size_t i = indeks(kljuc);
    Cvor* prethodni = nullptr;
    Cvor* p = slotovi_[i];

    while (p != nullptr && !(p->kljuc == kljuc)) {
        prethodni = p;
        p = p->sledeci;
    }

    if (p == nullptr)
        return false;

    if (prethodni == nullptr)
        slotovi_[i] = p->sledeci;
    else
        prethodni->sledeci = p->sledeci;

    delete p;
    --velicina_;
    return true;
}

template <typename K, typename V>
void HesTabela<K, V>::prosiri()
{
    std::size_t novi_broj_slotova = 2 * broj_slotova_ + 1;
    Cvor** novi_slotovi = new Cvor*[novi_broj_slotova]{};

    for (std::size_t i = 0; i < broj_slotova_; ++i) {
        Cvor* p = slotovi_[i];
        while (p != nullptr) {
            Cvor* sledeci = p->sledeci;
            std::size_t j = std::hash<K>{}(p->kljuc) % novi_broj_slotova;

            p->sledeci = novi_slotovi[j];
            novi_slotovi[j] = p;
            p = sledeci;
        }
    }

    delete[] slotovi_;
    slotovi_ = novi_slotovi;
    broj_slotova_ = novi_broj_slotova;
}

template <typename K, typename V>
void HesTabela<K, V>::ispisi() const
{
    for (std::size_t i = 0; i < broj_slotova_; ++i) {
        std::cout << "  " << i << ":";
        for (Cvor* p = slotovi_[i]; p != nullptr; p = p->sledeci)
            std::cout << " " << p->vrednost;
        std::cout << "\n";
    }
}

int main()
{
    // Evidencija osoba: kljuc je JMBG, vrednost ime.
    // Pocinje se od tri slota, kao na slici 10-05.
    HesTabela<long long, std::string> evidencija(3);

    evidencija.umetni(2507992710017, "Pera");
    evidencija.umetni(1203985710014, "Mika");
    evidencija.umetni(1411001715016, "Ana");

    std::cout << "Tabela sa " << evidencija.broj_slotova() << " slota:\n";
    evidencija.ispisi();

    // Faktor opterecenja je 1, pa ovo umetanje izaziva prosirivanje
    // na 2 * 3 + 1 = 7 slotova (slika 10-04).
    evidencija.umetni(1309004715016, "Jovana");

    std::cout << "\nPosle prosirivanja, tabela sa "
              << evidencija.broj_slotova() << " slotova:\n";
    evidencija.ispisi();

    std::string* ime = evidencija.pronadji(1411001715016);
    if (ime != nullptr)
        std::cout << "\nPronadjeno: " << *ime << "\n";

    // Umetanje postojeceg kljuca menja vrednost, broj elemenata ostaje isti.
    evidencija.umetni(1411001715016, "Ana Petrovic");
    std::cout << "Posle izmene: " << *evidencija.pronadji(1411001715016)
              << ", broj elemenata: " << evidencija.velicina() << "\n";

    evidencija.obrisi(1309004715016);
    std::cout << "\nPosle brisanja Jovane:\n";
    evidencija.ispisi();

    if (evidencija.pronadji(1309004715016) == nullptr)
        std::cout << "Jovane vise nema u evidenciji.\n";

    // Veci broj umetanja: tabela se vise puta prosiruje.
    HesTabela<int, int> kvadrati;
    for (int i = 0; i < 1000; ++i)
        kvadrati.umetni(i, i * i);

    std::cout << "\nElemenata: " << kvadrati.velicina()
              << ", slotova: " << kvadrati.broj_slotova()
              << ", 37 * 37 = " << *kvadrati.pronadji(37) << "\n";

    return 0;
}
