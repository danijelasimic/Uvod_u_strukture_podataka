// Hes-tabela sa otvorenim adresiranjem i linearnim ispitivanjem
// (glava 10, odeljak o otvorenom adresiranju). Funkcije pronadji i obrisi
// iste su kao u knjizi; ovde su dodati umetanje i preuredjivanje tabele.
//
// Niz slotova se alocira izrazom new Slot[m], pa tipovi K i V moraju
// imati podrazumevani konstruktor.

#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>

template <typename K, typename V>
class HesTabelaOA {
private:
    enum class Stanje { prazan, zauzet, mrtav };

    struct Slot {
        K kljuc;
        V vrednost;
        Stanje stanje = Stanje::prazan;
    };

    Slot* slotovi_;
    std::size_t broj_slotova_;
    std::size_t velicina_ = 0;
    std::size_t broj_mrtvih_ = 0;

    std::size_t indeks(const K& kljuc) const
    { return std::hash<K>{}(kljuc) % broj_slotova_; }

    bool previse_popunjena() const;
    void preuredi(std::size_t novi_broj_slotova);
    void smesti(const K& kljuc, const V& vrednost);

public:
    explicit HesTabelaOA(std::size_t m = 7);
    ~HesTabelaOA();
    HesTabelaOA(const HesTabelaOA&) = delete;
    HesTabelaOA& operator=(const HesTabelaOA&) = delete;

    V* pronadji(const K& kljuc);
    void umetni(const K& kljuc, const V& vrednost);
    bool obrisi(const K& kljuc);
    std::size_t velicina() const { return velicina_; }
    std::size_t broj_slotova() const { return broj_slotova_; }

    void ispisi() const;
};

template <typename K, typename V>
HesTabelaOA<K, V>::HesTabelaOA(std::size_t m)
    : slotovi_(new Slot[m]), broj_slotova_(m)
{
    assert(m > 0);
}

template <typename K, typename V>
HesTabelaOA<K, V>::~HesTabelaOA()
{
    delete[] slotovi_;
}

template <typename K, typename V>
V* HesTabelaOA<K, V>::pronadji(const K& kljuc)
{
    std::size_t h = indeks(kljuc);

    for (std::size_t i = 0; i < broj_slotova_; ++i) {
        Slot& s = slotovi_[(h + i) % broj_slotova_];

        if (s.stanje == Stanje::prazan)
            return nullptr;

        if (s.stanje == Stanje::zauzet && s.kljuc == kljuc)
            return &s.vrednost;
    }

    return nullptr;
}

template <typename K, typename V>
bool HesTabelaOA<K, V>::obrisi(const K& kljuc)
{
    std::size_t h = indeks(kljuc);

    for (std::size_t i = 0; i < broj_slotova_; ++i) {
        Slot& s = slotovi_[(h + i) % broj_slotova_];

        if (s.stanje == Stanje::prazan)
            return false;

        if (s.stanje == Stanje::zauzet && s.kljuc == kljuc) {
            s.stanje = Stanje::mrtav;
            --velicina_;
            ++broj_mrtvih_;
            return true;
        }
    }

    return false;
}

template <typename K, typename V>
void HesTabelaOA<K, V>::umetni(const K& kljuc, const V& vrednost)
{
    std::size_t h = indeks(kljuc);
    Slot* prvi_mrtav = nullptr;
    Slot* prvi_prazan = nullptr;

    // Kljuc se trazi do prvog praznog slota; usput se pamti prvi mrtav slot.
    for (std::size_t i = 0; i < broj_slotova_; ++i) {
        Slot& s = slotovi_[(h + i) % broj_slotova_];

        if (s.stanje == Stanje::prazan) {
            prvi_prazan = &s;
            break;
        }

        if (s.stanje == Stanje::mrtav) {
            if (prvi_mrtav == nullptr)
                prvi_mrtav = &s;
        }
        else if (s.kljuc == kljuc) {
            s.vrednost = vrednost;
            return;
        }
    }

    // Kljuca nema u tabeli. Ako bi novi element previse popunio tabelu,
    // ona se najpre preuredjuje, pa se element smesta u novu tabelu.
    if (previse_popunjena()) {
        // Ako bi i posle uklanjanja mrtvih slotova elementi zauzimali vise
        // od polovine dozvoljenog prostora (3/8 tabele), broj slotova se
        // povecava; inace je dovoljno ukloniti mrtve slotove.
        bool treba_rasti = 8 * (velicina_ + 1) > 3 * broj_slotova_;
        preuredi(treba_rasti ? 2 * broj_slotova_ + 1 : broj_slotova_);
        smesti(kljuc, vrednost);
        return;
    }

    Slot* cilj = prvi_mrtav != nullptr ? prvi_mrtav : prvi_prazan;
    assert(cilj != nullptr);

    if (cilj == prvi_mrtav)
        --broj_mrtvih_;

    cilj->kljuc = kljuc;
    cilj->vrednost = vrednost;
    cilj->stanje = Stanje::zauzet;
    ++velicina_;
}

// Tabela je previse popunjena ako bi posle umetanja zauzeti i mrtvi slotovi
// cinili vise od tri cetvrtine tabele. Mrtvi slotovi se racunaju jer se pri
// pretrazi ponasaju kao zauzeti.
template <typename K, typename V>
bool HesTabelaOA<K, V>::previse_popunjena() const
{
    return 4 * (velicina_ + broj_mrtvih_ + 1) > 3 * broj_slotova_;
}

// Pravi novi niz slotova i u njega ponovo smesta sve zauzete slotove.
// Mrtvi slotovi pri tome nestaju.
template <typename K, typename V>
void HesTabelaOA<K, V>::preuredi(std::size_t novi_broj_slotova)
{
    Slot* stari_slotovi = slotovi_;
    std::size_t stari_broj_slotova = broj_slotova_;

    slotovi_ = new Slot[novi_broj_slotova];
    broj_slotova_ = novi_broj_slotova;
    velicina_ = 0;
    broj_mrtvih_ = 0;

    for (std::size_t i = 0; i < stari_broj_slotova; ++i) {
        const Slot& s = stari_slotovi[i];
        if (s.stanje == Stanje::zauzet)
            smesti(s.kljuc, s.vrednost);
    }

    delete[] stari_slotovi;
}

// Smesta element za koji se zna da njegov kljuc nije u tabeli, u tabelu
// bez mrtvih slotova: dovoljno je naci prvi prazan slot.
template <typename K, typename V>
void HesTabelaOA<K, V>::smesti(const K& kljuc, const V& vrednost)
{
    std::size_t h = indeks(kljuc);
    std::size_t i = 0;

    while (slotovi_[(h + i) % broj_slotova_].stanje != Stanje::prazan)
        ++i;

    Slot& s = slotovi_[(h + i) % broj_slotova_];
    s.kljuc = kljuc;
    s.vrednost = vrednost;
    s.stanje = Stanje::zauzet;
    ++velicina_;
}

template <typename K, typename V>
void HesTabelaOA<K, V>::ispisi() const
{
    for (std::size_t i = 0; i < broj_slotova_; ++i) {
        const Slot& s = slotovi_[i];
        std::cout << "  " << i << ": ";
        if (s.stanje == Stanje::zauzet)
            std::cout << s.vrednost;
        else if (s.stanje == Stanje::mrtav)
            std::cout << "(mrtav)";
        std::cout << "\n";
    }
}

int main()
{
    // Primer sa slike 10-06: sedam slotova, kljuc je JMBG.
    HesTabelaOA<long long, std::string> evidencija;

    evidencija.umetni(2507992710017, "Pera");
    evidencija.umetni(1203985710014, "Mika");
    evidencija.umetni(1411001715016, "Ana");
    evidencija.umetni(1309004715016, "Jovana");   // h = 5, zavrsava u slotu 6
    evidencija.umetni(2006978710014, "Marko");    // h = 5, zavrsava u slotu 0

    std::cout << "Posle umetanja pet osoba:\n";
    evidencija.ispisi();

    // Primer sa slike 10-07: slot 6 postaje mrtav, a pretraga Marka
    // prelazi preko njega.
    evidencija.obrisi(1309004715016);
    std::cout << "\nPosle brisanja Jovane:\n";
    evidencija.ispisi();

    std::string* ime = evidencija.pronadji(2006978710014);
    std::cout << "Pretraga Marka: " << (ime != nullptr ? *ime : "nema ga")
              << "\n";

    // Izmena postojeceg kljuca ne sme da iskoristi mrtav slot 6.
    evidencija.umetni(2006978710014, "Marko Markovic");
    std::cout << "\nPosle izmene Markovih podataka:\n";
    evidencija.ispisi();

    // Novi element popunjava tabelu preko tri cetvrtine, pa se ona prosiruje.
    evidencija.umetni(1506990710023, "Lazar");
    std::cout << "\nPosle umetanja Lazara, tabela sa "
              << evidencija.broj_slotova() << " slotova:\n";
    evidencija.ispisi();

    // Mnogo umetanja i brisanja: mrtvi slotovi se povremeno uklanjaju.
    HesTabelaOA<int, int> brojevi;
    for (int krug = 0; krug < 100; ++krug) {
        for (int i = 0; i < 10; ++i)
            brojevi.umetni(krug * 10 + i, i);
        for (int i = 0; i < 10; ++i)
            brojevi.obrisi(krug * 10 + i);
    }
    brojevi.umetni(42, 42);

    std::cout << "\nPosle 1000 umetanja i 1000 brisanja: elemenata "
              << brojevi.velicina() << ", slotova " << brojevi.broj_slotova()
              << ", pronadji(42) = " << *brojevi.pronadji(42) << "\n";

    return 0;
}
