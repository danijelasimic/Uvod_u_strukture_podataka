// Binarno stablo pretrage (glava 8, "Binarna stabla pretrage").
//
// Klasa StabloPretrage<T> predstavlja skup elemenata tipa T; sam element
// je kljuc. Elementi se porede operatorom <, a dva elementa su jednaka ako
// nijedan nije manji od drugog. Skup cuva najvise jedan od jednakih
// elemenata.
//
// Invarijanta stabla pretrage:
//   za svaki cvor sa kljucem k, svi kljucevi u levom podstablu manji su
//   od k, a svi kljucevi u desnom podstablu veci su od k.
//
// Visina praznog stabla je -1, a stabla sa jednim cvorom 0.
//
// Umetanje, brisanje, obilasci u dubinu, racunanje visine i destruktor su
// rekurzivni, pa je dubina rekurzije jednaka visini stabla. Za stablo
// oblika lanca to je broj cvorova (videti README.md).
#ifndef STABLO_PRETRAGE_H
#define STABLO_PRETRAGE_H

#include <algorithm>
#include <cstddef>
#include <ostream>
#include <queue>
#include <stack>

template <typename T>
class StabloPretrage {
private:
    struct Cvor {
        T podatak;
        Cvor* levo = nullptr;
        Cvor* desno = nullptr;
    };

    Cvor* koren_ = nullptr;
    std::size_t velicina_ = 0;

    bool umetni(Cvor*& cvor, const T& x);
    bool obrisi(Cvor*& cvor, const T& x);
    const Cvor* najmanji(const Cvor* cvor) const;
    void unisti(Cvor* cvor);
    int visina(const Cvor* cvor) const;

    void ispisi_preorder(const Cvor* cvor, std::ostream& izlaz) const;
    void ispisi_inorder(const Cvor* cvor, std::ostream& izlaz) const;
    void ispisi_postorder(const Cvor* cvor, std::ostream& izlaz) const;

    bool invarijanta_vazi(const Cvor* cvor, const T* donja,
                          const T* gornja) const;

public:
    StabloPretrage() = default;
    ~StabloPretrage();
    StabloPretrage(const StabloPretrage&) = delete;
    StabloPretrage& operator=(const StabloPretrage&) = delete;

    bool sadrzi(const T& x) const;
    bool umetni(const T& x);
    bool obrisi(const T& x);

    std::size_t velicina() const { return velicina_; }
    bool prazno() const { return koren_ == nullptr; }
    int visina() const;

    // Rekurzivni obilasci u dubinu.
    void ispisi_preorder(std::ostream& izlaz) const;
    void ispisi_inorder(std::ostream& izlaz) const;
    void ispisi_postorder(std::ostream& izlaz) const;

    // Obilasci bez rekurzije.
    void ispisi_preorder_iterativno(std::ostream& izlaz) const;
    void ispisi_inorder_iterativno(std::ostream& izlaz) const;
    void ispisi_postorder_iterativno(std::ostream& izlaz) const;
    void ispisi_po_nivoima(std::ostream& izlaz) const;

    // Sluzi samo testovima: proverava invarijantu u svakom cvoru.
    bool invarijanta_vazi() const;
};

// ---------------------------------------------------------------------
// Pretraga i umetanje
// ---------------------------------------------------------------------

template <typename T>
bool StabloPretrage<T>::sadrzi(const T& x) const
{
    const Cvor* cvor = koren_;
    while (cvor != nullptr) {
        if (x < cvor->podatak)
            cvor = cvor->levo;
        else if (cvor->podatak < x)
            cvor = cvor->desno;
        else
            return true;
    }
    return false;
}

// Parametar cvor je referenca na pokazivac u samoj strukturi: na koren_
// ili na polje levo/desno nekog cvora. Dodela cvor = new Cvor{x} zato
// direktno povezuje novi list sa njegovim roditeljem.
template <typename T>
bool StabloPretrage<T>::umetni(Cvor*& cvor, const T& x)
{
    if (cvor == nullptr) {
        cvor = new Cvor{x};
        return true;
    }

    if (x < cvor->podatak)
        return umetni(cvor->levo, x);
    if (cvor->podatak < x)
        return umetni(cvor->desno, x);
    return false;
}

template <typename T>
bool StabloPretrage<T>::umetni(const T& x)
{
    if (umetni(koren_, x)) {
        ++velicina_;
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------
// Brisanje
// ---------------------------------------------------------------------

// Pretpostavlja se da podstablo nije prazno.
template <typename T>
auto StabloPretrage<T>::najmanji(const Cvor* cvor) const -> const Cvor*
{
    while (cvor->levo != nullptr)
        cvor = cvor->levo;
    return cvor;
}

template <typename T>
bool StabloPretrage<T>::obrisi(Cvor*& cvor, const T& x)
{
    if (cvor == nullptr)
        return false;

    if (x < cvor->podatak)
        return obrisi(cvor->levo, x);
    if (cvor->podatak < x)
        return obrisi(cvor->desno, x);

    // Dva deteta: kljuc sledbenika prelazi u ovaj cvor, a sam sledbenik se
    // brise iz desnog podstabla. On nema levo dete, pa se tamo brise kao
    // list ili kao cvor sa jednim detetom.
    if (cvor->levo != nullptr && cvor->desno != nullptr) {
        const Cvor* sledbenik = najmanji(cvor->desno);
        cvor->podatak = sledbenik->podatak;
        return obrisi(cvor->desno, cvor->podatak);
    }

    // Najvise jedno dete: njegovo podstablo preuzima mesto cvora.
    Cvor* stari = cvor;
    if (cvor->levo == nullptr)
        cvor = cvor->desno;
    else
        cvor = cvor->levo;

    delete stari;
    return true;
}

template <typename T>
bool StabloPretrage<T>::obrisi(const T& x)
{
    if (obrisi(koren_, x)) {
        --velicina_;
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------
// Destruktor i visina (postfiksni obilazak)
// ---------------------------------------------------------------------

template <typename T>
void StabloPretrage<T>::unisti(Cvor* cvor)
{
    if (cvor == nullptr)
        return;

    unisti(cvor->levo);
    unisti(cvor->desno);
    delete cvor;
}

template <typename T>
StabloPretrage<T>::~StabloPretrage()
{
    unisti(koren_);
}

template <typename T>
int StabloPretrage<T>::visina(const Cvor* cvor) const
{
    if (cvor == nullptr)
        return -1;

    return 1 + std::max(visina(cvor->levo), visina(cvor->desno));
}

template <typename T>
int StabloPretrage<T>::visina() const
{
    return visina(koren_);
}

// ---------------------------------------------------------------------
// Rekurzivni obilasci u dubinu
// ---------------------------------------------------------------------
// Tri funkcije razlikuju se samo po polozaju ispisa u odnosu na dva
// rekurzivna poziva. Posle svakog elementa ispisuje se razmak, kao u glavi.

template <typename T>
void StabloPretrage<T>::ispisi_preorder(const Cvor* cvor,
                                        std::ostream& izlaz) const
{
    if (cvor == nullptr)
        return;

    izlaz << cvor->podatak << ' ';
    ispisi_preorder(cvor->levo, izlaz);
    ispisi_preorder(cvor->desno, izlaz);
}

template <typename T>
void StabloPretrage<T>::ispisi_inorder(const Cvor* cvor,
                                       std::ostream& izlaz) const
{
    if (cvor == nullptr)
        return;

    ispisi_inorder(cvor->levo, izlaz);
    izlaz << cvor->podatak << ' ';
    ispisi_inorder(cvor->desno, izlaz);
}

template <typename T>
void StabloPretrage<T>::ispisi_postorder(const Cvor* cvor,
                                         std::ostream& izlaz) const
{
    if (cvor == nullptr)
        return;

    ispisi_postorder(cvor->levo, izlaz);
    ispisi_postorder(cvor->desno, izlaz);
    izlaz << cvor->podatak << ' ';
}

template <typename T>
void StabloPretrage<T>::ispisi_preorder(std::ostream& izlaz) const
{
    ispisi_preorder(koren_, izlaz);
}

template <typename T>
void StabloPretrage<T>::ispisi_inorder(std::ostream& izlaz) const
{
    ispisi_inorder(koren_, izlaz);
}

template <typename T>
void StabloPretrage<T>::ispisi_postorder(std::ostream& izlaz) const
{
    ispisi_postorder(koren_, izlaz);
}

// ---------------------------------------------------------------------
// Obilasci bez rekurzije
// ---------------------------------------------------------------------

// Na steku su koreni podstabala koja tek treba obici. Desno dete stavlja
// se pre levog, da bi levo podstablo bilo obradjeno prvo.
template <typename T>
void StabloPretrage<T>::ispisi_preorder_iterativno(std::ostream& izlaz) const
{
    if (koren_ == nullptr)
        return;

    std::stack<const Cvor*> stek;
    stek.push(koren_);

    while (!stek.empty()) {
        const Cvor* cvor = stek.top();
        stek.pop();
        izlaz << cvor->podatak << ' ';

        if (cvor->desno != nullptr)
            stek.push(cvor->desno);
        if (cvor->levo != nullptr)
            stek.push(cvor->levo);
    }
}

// Na steku su cvorovi cije levo podstablo se upravo obilazi, pa njihov
// ispis tek predstoji.
template <typename T>
void StabloPretrage<T>::ispisi_inorder_iterativno(std::ostream& izlaz) const
{
    std::stack<const Cvor*> stek;
    const Cvor* cvor = koren_;

    while (cvor != nullptr || !stek.empty()) {
        while (cvor != nullptr) {
            stek.push(cvor);
            cvor = cvor->levo;
        }

        cvor = stek.top();
        stek.pop();
        izlaz << cvor->podatak << ' ';
        cvor = cvor->desno;
    }
}

// Kao infiksni obilazak, ali cvor sa vrha steka ne sme da se ispise dok
// njegovo desno podstablo nije obidjeno. Pokazivac poslednji pamti
// poslednji ispisani cvor: ako je to desno dete cvora sa vrha, desno
// podstablo je zavrseno.
template <typename T>
void StabloPretrage<T>::ispisi_postorder_iterativno(std::ostream& izlaz) const
{
    std::stack<const Cvor*> stek;
    const Cvor* cvor = koren_;
    const Cvor* poslednji = nullptr;

    while (cvor != nullptr || !stek.empty()) {
        while (cvor != nullptr) {
            stek.push(cvor);
            cvor = cvor->levo;
        }

        const Cvor* vrh = stek.top();
        bool desno_obidjeno = vrh->desno == nullptr || vrh->desno == poslednji;

        if (desno_obidjeno) {
            izlaz << vrh->podatak << ' ';
            poslednji = vrh;
            stek.pop();
        } else {
            cvor = vrh->desno;
        }
    }
}

// Na pocetku obrade jednog nivoa red sadrzi tacno cvorove tog nivoa.
template <typename T>
void StabloPretrage<T>::ispisi_po_nivoima(std::ostream& izlaz) const
{
    if (koren_ == nullptr)
        return;

    std::queue<const Cvor*> red;
    red.push(koren_);

    while (!red.empty()) {
        std::size_t broj_na_nivou = red.size();
        for (std::size_t i = 0; i < broj_na_nivou; ++i) {
            const Cvor* cvor = red.front();
            red.pop();

            if (i != 0)
                izlaz << ' ';
            izlaz << cvor->podatak;

            if (cvor->levo != nullptr)
                red.push(cvor->levo);
            if (cvor->desno != nullptr)
                red.push(cvor->desno);
        }
        izlaz << '\n';
    }
}

// ---------------------------------------------------------------------
// Provera invarijante
// ---------------------------------------------------------------------

// Svi kljucevi podstabla moraju biti strogo izmedju *donja i *gornja.
// Pokazivac nullptr znaci da granica ne postoji. Granice se prenose
// naniz, jer uslov vazi za sve pretke, a ne samo za roditelja.
template <typename T>
bool StabloPretrage<T>::invarijanta_vazi(const Cvor* cvor, const T* donja,
                                         const T* gornja) const
{
    if (cvor == nullptr)
        return true;

    if (donja != nullptr && !(*donja < cvor->podatak))
        return false;
    if (gornja != nullptr && !(cvor->podatak < *gornja))
        return false;

    return invarijanta_vazi(cvor->levo, donja, &cvor->podatak)
        && invarijanta_vazi(cvor->desno, &cvor->podatak, gornja);
}

template <typename T>
bool StabloPretrage<T>::invarijanta_vazi() const
{
    return invarijanta_vazi(koren_, nullptr, nullptr);
}

#endif
