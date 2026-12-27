// B-stablo minimalnog stepena t: uredjeni skup elemenata tipa T.
//
// Glava 11, odeljak o B-stablu. Funkcije sadrzi i podeli_dete odgovaraju
// listinzima iz knjige. Umetanje koristi deljenje unapred, a brisanje
// popunjavanje unapred: pri silasku se obezbedjuje da svaki cvor u koji se
// prelazi ima bar t kljuceva, pa se nikada ne vraca ka korenu.
//
// Prevodjenje:  g++ -std=c++17 -Wall -Wextra -pedantic b_stablo.cpp -o b_stablo

#include <cassert>
#include <cstddef>
#include <iostream>
#include <random>
#include <vector>

template <typename T>
class BStablo {
    struct Cvor {
        std::vector<T> kljucevi;
        std::vector<Cvor*> deca;

        bool list() const { return deca.empty(); }
    };

    Cvor* koren_ = nullptr;
    std::size_t t_;
    std::size_t velicina_ = 0;

    void podeli_dete(Cvor* roditelj, std::size_t i);

    // Pomocne funkcije za brisanje.
    bool obrisi_iz(Cvor* cvor, const T& x);
    void popuni_dete(Cvor* roditelj, std::size_t i);
    void pozajmi_od_levog(Cvor* roditelj, std::size_t i);
    void pozajmi_od_desnog(Cvor* roditelj, std::size_t i);
    void spoji_decu(Cvor* roditelj, std::size_t i);

    static void obrisi_podstablo(Cvor* cvor);

public:
    explicit BStablo(std::size_t t) : t_(t)
    {
        assert(t >= 2);
    }
    ~BStablo() { obrisi_podstablo(koren_); }

    BStablo(const BStablo&) = delete;
    BStablo& operator=(const BStablo&) = delete;

    bool sadrzi(const T& x) const;
    bool umetni(const T& x);
    bool obrisi(const T& x);

    std::size_t velicina() const { return velicina_; }
    int visina() const;
    void ispisi_po_nivoima(std::ostream& izlaz) const;
};

// Visina stabla je mala, pa je rekurzija ovde bezbedna.
template <typename T>
void BStablo<T>::obrisi_podstablo(Cvor* cvor)
{
    if (cvor == nullptr)
        return;
    for (Cvor* dete : cvor->deca)
        obrisi_podstablo(dete);
    delete cvor;
}

template <typename T>
bool BStablo<T>::sadrzi(const T& x) const
{
    const Cvor* cvor = koren_;

    while (cvor != nullptr) {
        std::size_t i = 0;
        while (i < cvor->kljucevi.size() && cvor->kljucevi[i] < x)
            ++i;

        if (i < cvor->kljucevi.size() && !(x < cvor->kljucevi[i]))
            return true;

        if (cvor->list())
            return false;

        cvor = cvor->deca[i];
    }
    return false;
}

template <typename T>
void BStablo<T>::podeli_dete(Cvor* roditelj, std::size_t i)
{
    Cvor* levi = roditelj->deca[i];
    Cvor* desni = new Cvor;

    for (std::size_t j = t_; j < 2 * t_ - 1; ++j)
        desni->kljucevi.push_back(levi->kljucevi[j]);
    if (!levi->list())
        for (std::size_t j = t_; j < 2 * t_; ++j)
            desni->deca.push_back(levi->deca[j]);

    T srednji = levi->kljucevi[t_ - 1];
    levi->kljucevi.resize(t_ - 1);
    if (!levi->list())
        levi->deca.resize(t_);

    roditelj->kljucevi.insert(roditelj->kljucevi.begin() + i, srednji);
    roditelj->deca.insert(roditelj->deca.begin() + i + 1, desni);
}

template <typename T>
bool BStablo<T>::umetni(const T& x)
{
    if (koren_ == nullptr) {
        koren_ = new Cvor;
        koren_->kljucevi.push_back(x);
        ++velicina_;
        return true;
    }

    // Pun koren se deli pre silaska; to je jedini nacin da visina poraste.
    if (koren_->kljucevi.size() == 2 * t_ - 1) {
        Cvor* novi_koren = new Cvor;
        novi_koren->deca.push_back(koren_);
        koren_ = novi_koren;
        podeli_dete(koren_, 0);
    }

    // Invarijanta umetanja: cvor nikada nije pun.
    Cvor* cvor = koren_;
    while (true) {
        std::size_t i = 0;
        while (i < cvor->kljucevi.size() && cvor->kljucevi[i] < x)
            ++i;

        if (i < cvor->kljucevi.size() && !(x < cvor->kljucevi[i]))
            return false;  // kljuc vec postoji

        if (cvor->list()) {
            cvor->kljucevi.insert(cvor->kljucevi.begin() + i, x);
            ++velicina_;
            return true;
        }

        if (cvor->deca[i]->kljucevi.size() == 2 * t_ - 1) {
            podeli_dete(cvor, i);
            // Srednji kljuc deteta je sada cvor->kljucevi[i].
            if (cvor->kljucevi[i] < x)
                ++i;
            else if (!(x < cvor->kljucevi[i]))
                return false;
        }
        cvor = cvor->deca[i];
    }
}

// --- Brisanje ---------------------------------------------------------------

template <typename T>
bool BStablo<T>::obrisi(const T& x)
{
    if (koren_ == nullptr)
        return false;

    bool obrisan = obrisi_iz(koren_, x);

    // Koren je mogao ostati bez kljuceva: tada visina opada za jedan.
    if (koren_->kljucevi.empty()) {
        Cvor* stari = koren_;
        koren_ = stari->list() ? nullptr : stari->deca[0];
        delete stari;
    }

    if (obrisan)
        --velicina_;
    return obrisan;
}

// Preduslov: cvor je koren ili ima bar t kljuceva.
template <typename T>
bool BStablo<T>::obrisi_iz(Cvor* cvor, const T& x)
{
    std::size_t i = 0;
    while (i < cvor->kljucevi.size() && cvor->kljucevi[i] < x)
        ++i;
    bool u_cvoru = i < cvor->kljucevi.size() && !(x < cvor->kljucevi[i]);

    if (u_cvoru && cvor->list()) {
        cvor->kljucevi.erase(cvor->kljucevi.begin() + i);
        return true;
    }

    if (u_cvoru) {
        Cvor* levo = cvor->deca[i];
        Cvor* desno = cvor->deca[i + 1];

        if (levo->kljucevi.size() >= t_) {
            // Zamena prethodnikom: najveci kljuc u levom podstablu.
            Cvor* c = levo;
            while (!c->list())
                c = c->deca.back();
            cvor->kljucevi[i] = c->kljucevi.back();
            return obrisi_iz(levo, cvor->kljucevi[i]);
        }
        if (desno->kljucevi.size() >= t_) {
            // Zamena sledbenikom: najmanji kljuc u desnom podstablu.
            Cvor* c = desno;
            while (!c->list())
                c = c->deca.front();
            cvor->kljucevi[i] = c->kljucevi.front();
            return obrisi_iz(desno, cvor->kljucevi[i]);
        }
        // Oba deteta imaju po t-1 kljuceva: x silazi u spojeni cvor.
        spoji_decu(cvor, i);
        return obrisi_iz(levo, x);
    }

    if (cvor->list())
        return false;  // kljuca nema u stablu

    // Pre silaska dete mora imati bar t kljuceva.
    if (cvor->deca[i]->kljucevi.size() == t_ - 1) {
        popuni_dete(cvor, i);
        // Posle spajanja sa levim bratom dete je pomereno za jedno mesto ulevo.
        if (i > cvor->kljucevi.size())
            i = cvor->kljucevi.size();
    }
    return obrisi_iz(cvor->deca[i], x);
}

template <typename T>
void BStablo<T>::popuni_dete(Cvor* roditelj, std::size_t i)
{
    std::size_t k = roditelj->kljucevi.size();

    if (i > 0 && roditelj->deca[i - 1]->kljucevi.size() >= t_)
        pozajmi_od_levog(roditelj, i);
    else if (i < k && roditelj->deca[i + 1]->kljucevi.size() >= t_)
        pozajmi_od_desnog(roditelj, i);
    else if (i < k)
        spoji_decu(roditelj, i);
    else
        spoji_decu(roditelj, i - 1);
}

// Kljuc iz roditelja silazi u dete, a najveci kljuc levog brata penje se u roditelja.
template <typename T>
void BStablo<T>::pozajmi_od_levog(Cvor* roditelj, std::size_t i)
{
    Cvor* dete = roditelj->deca[i];
    Cvor* brat = roditelj->deca[i - 1];

    dete->kljucevi.insert(dete->kljucevi.begin(), roditelj->kljucevi[i - 1]);
    roditelj->kljucevi[i - 1] = brat->kljucevi.back();
    brat->kljucevi.pop_back();

    if (!brat->list()) {
        dete->deca.insert(dete->deca.begin(), brat->deca.back());
        brat->deca.pop_back();
    }
}

// Kljuc iz roditelja silazi u dete, a najmanji kljuc desnog brata penje se u roditelja.
template <typename T>
void BStablo<T>::pozajmi_od_desnog(Cvor* roditelj, std::size_t i)
{
    Cvor* dete = roditelj->deca[i];
    Cvor* brat = roditelj->deca[i + 1];

    dete->kljucevi.push_back(roditelj->kljucevi[i]);
    roditelj->kljucevi[i] = brat->kljucevi.front();
    brat->kljucevi.erase(brat->kljucevi.begin());

    if (!brat->list()) {
        dete->deca.push_back(brat->deca.front());
        brat->deca.erase(brat->deca.begin());
    }
}

// Spaja decu i i i+1, zajedno sa kljucem roditelja izmedju njih.
// Spojeni cvor ima (t-1) + 1 + (t-1) = 2t-1 kljuceva.
template <typename T>
void BStablo<T>::spoji_decu(Cvor* roditelj, std::size_t i)
{
    Cvor* levo = roditelj->deca[i];
    Cvor* desno = roditelj->deca[i + 1];

    levo->kljucevi.push_back(roditelj->kljucevi[i]);
    for (const T& kljuc : desno->kljucevi)
        levo->kljucevi.push_back(kljuc);
    for (Cvor* dete : desno->deca)
        levo->deca.push_back(dete);

    roditelj->kljucevi.erase(roditelj->kljucevi.begin() + i);
    roditelj->deca.erase(roditelj->deca.begin() + i + 1);
    delete desno;
}

// --- Visina i ispis -----------------------------------------------------------

template <typename T>
int BStablo<T>::visina() const
{
    if (koren_ == nullptr)
        return -1;
    int h = 0;
    for (const Cvor* c = koren_; !c->list(); c = c->deca[0])
        ++h;
    return h;
}

template <typename T>
void BStablo<T>::ispisi_po_nivoima(std::ostream& izlaz) const
{
    std::vector<const Cvor*> nivo;
    if (koren_ != nullptr)
        nivo.push_back(koren_);

    int dubina = 0;
    while (!nivo.empty()) {
        std::vector<const Cvor*> sledeci;
        izlaz << "dubina " << dubina << ":";
        for (const Cvor* c : nivo) {
            izlaz << " [";
            for (std::size_t j = 0; j < c->kljucevi.size(); ++j)
                izlaz << (j > 0 ? " " : "") << c->kljucevi[j];
            izlaz << "]";
            for (const Cvor* dete : c->deca)
                sledeci.push_back(dete);
        }
        izlaz << '\n';
        nivo = sledeci;
        ++dubina;
    }
}

int main()
{
    // Primer iz knjige: t = 3, kljucevi se umecu redom.
    BStablo<int> stablo(3);
    for (int x : {3, 6, 7, 9, 12, 19, 21, 25, 26, 30, 32, 35, 40, 41})
        stablo.umetni(x);
    std::cout << "Pre umetanja 45 (slika 11-05a):\n";
    stablo.ispisi_po_nivoima(std::cout);

    stablo.umetni(45);
    std::cout << "\nPosle umetanja 45 (slika 11-05c):\n";
    stablo.ispisi_po_nivoima(std::cout);

    stablo.umetni(50);
    std::cout << "\nPosle umetanja 50 (slika 11-04):\n";
    stablo.ispisi_po_nivoima(std::cout);

    std::cout << std::boolalpha;
    std::cout << "sadrzi(30): " << stablo.sadrzi(30) << '\n';
    std::cout << "sadrzi(13): " << stablo.sadrzi(13) << '\n';

    stablo.umetni(55);
    stablo.umetni(60);
    std::cout << "\nPosle umetanja 55 i 60 (slika 11-06a):\n";
    stablo.ispisi_po_nivoima(std::cout);

    stablo.umetni(62);
    std::cout << "\nPosle umetanja 62 (slika 11-06b), visina " << stablo.visina() << ":\n";
    stablo.ispisi_po_nivoima(std::cout);

    // Brisanje 26 iz korena: koren i njegova deca se spajaju, visina opada.
    stablo.obrisi(26);
    std::cout << "\nPosle brisanja 26, visina " << stablo.visina() << ":\n";
    stablo.ispisi_po_nivoima(std::cout);

    // Brisanje iz listova: pozajmljivanje od brata i spajanje.
    for (int x : {3, 6, 9})
        stablo.obrisi(x);
    std::cout << "\nPosle brisanja 3, 6 i 9:\n";
    stablo.ispisi_po_nivoima(std::cout);

    // Veliko stablo: visina ostaje veoma mala.
    BStablo<int> veliko(128);
    std::mt19937 generator(2026);
    std::uniform_int_distribution<int> raspodela(0, 2000000000);
    while (veliko.velicina() < 1000000)
        veliko.umetni(raspodela(generator));
    std::cout << "\nB-stablo sa t = 128 i " << veliko.velicina()
              << " kljuceva ima visinu " << veliko.visina() << ".\n";

    return 0;
}
