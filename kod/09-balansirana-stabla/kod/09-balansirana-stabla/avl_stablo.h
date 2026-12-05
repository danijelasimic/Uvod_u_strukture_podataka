// AVL stablo (glava 9, "Balansirana stabla").
//
// Klasa AVLStablo<T> predstavlja skup elemenata tipa T, kao i
// StabloPretrage<T> iz glave 8. Elementi se porede operatorom <, a dva
// elementa su jednaka ako nijedan nije manji od drugog.
//
// Invarijanta stabla pretrage:
//   za svaki cvor sa kljucem k, svi kljucevi u levom podstablu manji su
//   od k, a svi kljucevi u desnom podstablu veci su od k.
//
// Invarijanta AVL stabla:
//   za svaki cvor u vazi |f(u)| <= 1, gde je f(u) = h_L - h_D razlika
//   visina levog i desnog podstabla (faktor ravnoteze).
//
// Invarijanta polja visina:
//   u svakom cvoru polje visina jednako je visini podstabla ciji je on
//   koren, odnosno 1 + max(h_L, h_D).
//
// Visina praznog stabla je -1, a stabla sa jednim cvorom 0.
//
// Umetanje, brisanje i destruktor su rekurzivni, ali je dubina rekurzije
// jednaka visini stabla, a ona je najvise 2 log2 n (teorema iz glave).
#ifndef AVL_STABLO_H
#define AVL_STABLO_H

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <ostream>
#include <queue>

template <typename T>
class AVLStablo {
private:
    struct Cvor {
        T podatak;
        Cvor* levo = nullptr;
        Cvor* desno = nullptr;
        int visina = 0;
    };

    Cvor* koren_ = nullptr;
    std::size_t velicina_ = 0;

    static int visina(const Cvor* cvor)
    { return cvor == nullptr ? -1 : cvor->visina; }

    static void azuriraj_visinu(Cvor* cvor)
    { cvor->visina = 1 + std::max(visina(cvor->levo), visina(cvor->desno)); }

    static int faktor_ravnoteze(const Cvor* cvor)
    { return visina(cvor->levo) - visina(cvor->desno); }

    static void rotiraj_udesno(Cvor*& cvor);
    static void rotiraj_ulevo(Cvor*& cvor);
    static void uravnotezi(Cvor*& cvor);

    bool umetni(Cvor*& cvor, const T& x);
    bool obrisi(Cvor*& cvor, const T& x);
    static const Cvor* najmanji(const Cvor* cvor);
    void unisti(Cvor* cvor);

    void ispisi_inorder(const Cvor* cvor, std::ostream& izlaz) const;
    void ispisi_preorder(const Cvor* cvor, std::ostream& izlaz) const;

    bool invarijanta_vazi(const Cvor* cvor, const T* donja,
                          const T* gornja) const;

public:
    AVLStablo() = default;
    ~AVLStablo();
    AVLStablo(const AVLStablo&) = delete;
    AVLStablo& operator=(const AVLStablo&) = delete;

    bool sadrzi(const T& x) const;
    bool umetni(const T& x);
    bool obrisi(const T& x);

    std::size_t velicina() const { return velicina_; }
    bool prazno() const { return koren_ == nullptr; }
    int visina() const { return visina(koren_); }

    void ispisi_inorder(std::ostream& izlaz) const;
    void ispisi_preorder(std::ostream& izlaz) const;
    void ispisi_po_nivoima(std::ostream& izlaz) const;

    // Sluzi samo testovima: proverava sve tri invarijante u svakom cvoru.
    bool invarijanta_vazi() const;
};

// ---------------------------------------------------------------------
// Rotacije
// ---------------------------------------------------------------------
// Parametar cvor je referenca na pokazivac koji vodi do korena podstabla
// (koren_ ili polje levo/desno roditelja), pa rotacija sama upisuje novi
// koren na mesto starog. Promenljive a i b odgovaraju cvorovima A i B sa
// slike LL slucaja.

template <typename T>
void AVLStablo<T>::rotiraj_udesno(Cvor*& cvor)
{
    Cvor* a = cvor;
    Cvor* b = a->levo;
    a->levo = b->desno;
    b->desno = a;

    // a je sada dete cvora b, pa se njegova visina racuna prva.
    azuriraj_visinu(a);
    azuriraj_visinu(b);
    cvor = b;
}

template <typename T>
void AVLStablo<T>::rotiraj_ulevo(Cvor*& cvor)
{
    Cvor* a = cvor;
    Cvor* b = a->desno;
    a->desno = b->levo;
    b->levo = a;

    azuriraj_visinu(a);
    azuriraj_visinu(b);
    cvor = b;
}

// Poziva se za neprazno podstablo cija su oba podstabla uravnotezena i
// imaju ispravno zabelezene visine.
template <typename T>
void AVLStablo<T>::uravnotezi(Cvor*& cvor)
{
    azuriraj_visinu(cvor);
    const int f = faktor_ravnoteze(cvor);

    if (f > 1) {
        if (faktor_ravnoteze(cvor->levo) < 0)
            rotiraj_ulevo(cvor->levo);      // LR slucaj
        rotiraj_udesno(cvor);
    } else if (f < -1) {
        if (faktor_ravnoteze(cvor->desno) > 0)
            rotiraj_udesno(cvor->desno);    // RL slucaj
        rotiraj_ulevo(cvor);
    }
}

// ---------------------------------------------------------------------
// Pretraga i umetanje
// ---------------------------------------------------------------------

// Ista kao u glavi 8: pretraga ne zavisi od uslova ravnoteze.
template <typename T>
bool AVLStablo<T>::sadrzi(const T& x) const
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

// Od umetanja u glavi 8 razlikuje se samo pozivom uravnotezi(cvor) na
// povratku ka korenu.
template <typename T>
bool AVLStablo<T>::umetni(Cvor*& cvor, const T& x)
{
    if (cvor == nullptr) {
        cvor = new Cvor{x};
        return true;
    }

    bool umetnut;
    if (x < cvor->podatak)
        umetnut = umetni(cvor->levo, x);
    else if (cvor->podatak < x)
        umetnut = umetni(cvor->desno, x);
    else
        return false;

    uravnotezi(cvor);
    return umetnut;
}

template <typename T>
bool AVLStablo<T>::umetni(const T& x)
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
auto AVLStablo<T>::najmanji(const Cvor* cvor) -> const Cvor*
{
    while (cvor->levo != nullptr)
        cvor = cvor->levo;
    return cvor;
}

// Kao brisanje u glavi 8, uz poziv uravnotezi(cvor) na povratku. On se
// izvodi u svakom cvoru na putanji, ukljucujuci i putanju do sledbenika,
// pa rotacije mogu biti potrebne na vise nivoa.
template <typename T>
bool AVLStablo<T>::obrisi(Cvor*& cvor, const T& x)
{
    if (cvor == nullptr)
        return false;

    bool obrisan;
    if (x < cvor->podatak) {
        obrisan = obrisi(cvor->levo, x);
    } else if (cvor->podatak < x) {
        obrisan = obrisi(cvor->desno, x);
    } else if (cvor->levo != nullptr && cvor->desno != nullptr) {
        // Dva deteta: kljuc sledbenika prelazi u ovaj cvor, a sam
        // sledbenik se brise iz desnog podstabla.
        cvor->podatak = najmanji(cvor->desno)->podatak;
        obrisan = obrisi(cvor->desno, cvor->podatak);
    } else {
        // Najvise jedno dete. Njegovo podstablo je AVL stablo sa ispravnim
        // visinama, pa na ovom mestu nema sta da se uravnotezi.
        Cvor* stari = cvor;
        if (cvor->levo == nullptr)
            cvor = cvor->desno;
        else
            cvor = cvor->levo;

        delete stari;
        return true;
    }

    uravnotezi(cvor);
    return obrisan;
}

template <typename T>
bool AVLStablo<T>::obrisi(const T& x)
{
    if (obrisi(koren_, x)) {
        --velicina_;
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------
// Destruktor (postfiksni obilazak)
// ---------------------------------------------------------------------

template <typename T>
void AVLStablo<T>::unisti(Cvor* cvor)
{
    if (cvor == nullptr)
        return;

    unisti(cvor->levo);
    unisti(cvor->desno);
    delete cvor;
}

template <typename T>
AVLStablo<T>::~AVLStablo()
{
    unisti(koren_);
}

// ---------------------------------------------------------------------
// Ispis
// ---------------------------------------------------------------------

template <typename T>
void AVLStablo<T>::ispisi_inorder(const Cvor* cvor, std::ostream& izlaz) const
{
    if (cvor == nullptr)
        return;

    ispisi_inorder(cvor->levo, izlaz);
    izlaz << cvor->podatak << ' ';
    ispisi_inorder(cvor->desno, izlaz);
}

template <typename T>
void AVLStablo<T>::ispisi_inorder(std::ostream& izlaz) const
{
    ispisi_inorder(koren_, izlaz);
}

// Prefiksni obilazak jednoznacno odredjuje oblik stabla pretrage, pa ga
// testovi koriste za poredjenje sa slikama iz glave.
template <typename T>
void AVLStablo<T>::ispisi_preorder(const Cvor* cvor, std::ostream& izlaz) const
{
    if (cvor == nullptr)
        return;

    izlaz << cvor->podatak << ' ';
    ispisi_preorder(cvor->levo, izlaz);
    ispisi_preorder(cvor->desno, izlaz);
}

template <typename T>
void AVLStablo<T>::ispisi_preorder(std::ostream& izlaz) const
{
    ispisi_preorder(koren_, izlaz);
}

// Na pocetku obrade jednog nivoa red sadrzi tacno cvorove tog nivoa.
template <typename T>
void AVLStablo<T>::ispisi_po_nivoima(std::ostream& izlaz) const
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
// Provera invarijanti
// ---------------------------------------------------------------------

// Uredjenost se proverava granicama koje se prenose nanize, kao u glavi 8
// (nullptr znaci da granice nema). Za polje visina dovoljno je proveriti
// da je jednako 1 + max visina dece, jer se provera izvodi u svakom cvoru,
// pa su visine dece vec proverene.
template <typename T>
bool AVLStablo<T>::invarijanta_vazi(const Cvor* cvor, const T* donja,
                                    const T* gornja) const
{
    if (cvor == nullptr)
        return true;

    if (donja != nullptr && !(*donja < cvor->podatak))
        return false;
    if (gornja != nullptr && !(cvor->podatak < *gornja))
        return false;

    if (!invarijanta_vazi(cvor->levo, donja, &cvor->podatak)
        || !invarijanta_vazi(cvor->desno, &cvor->podatak, gornja))
        return false;

    const int ocekivana = 1 + std::max(visina(cvor->levo), visina(cvor->desno));
    return cvor->visina == ocekivana && std::abs(faktor_ravnoteze(cvor)) <= 1;
}

template <typename T>
bool AVLStablo<T>::invarijanta_vazi() const
{
    return invarijanta_vazi(koren_, nullptr, nullptr);
}

#endif
