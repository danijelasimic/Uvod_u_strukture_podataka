// Testovi klase AVLStablo.
//
// Testovi se oslanjaju na assert, pa program ne treba prevoditi
// sa definisanim makroom NDEBUG.

#include "avl_stablo.h"

#include <cassert>
#include <cmath>
#include <initializer_list>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

// Jednostavan generator pseudoslucajnih brojeva, isti na svim sistemima.
unsigned seme = 12345;

unsigned slucajan()
{
    seme = seme * 1103515245u + 12345u;
    return seme >> 16;
}

std::string inorder(const AVLStablo<int>& s)
{
    std::ostringstream izlaz;
    s.ispisi_inorder(izlaz);
    return izlaz.str();
}

// Prefiksni obilazak jednoznacno odredjuje oblik stabla pretrage.
std::string preorder(const AVLStablo<int>& s)
{
    std::ostringstream izlaz;
    s.ispisi_preorder(izlaz);
    return izlaz.str();
}

std::string po_nivoima(const AVLStablo<int>& s)
{
    std::ostringstream izlaz;
    s.ispisi_po_nivoima(izlaz);
    return izlaz.str();
}

void napravi(AVLStablo<int>& s, std::initializer_list<int> kljucevi)
{
    for (int x : kljucevi)
        s.umetni(x);
}

// Teorema iz glave: h <= 2 log2 n za n >= 1.
bool visina_u_granicama(const AVLStablo<int>& s)
{
    if (s.prazno())
        return s.visina() == -1;
    return s.visina() <= 2 * std::log2(static_cast<double>(s.velicina()));
}

void test_prazno_stablo()
{
    AVLStablo<int> s;
    assert(s.prazno());
    assert(s.velicina() == 0);
    assert(s.visina() == -1);
    assert(!s.sadrzi(5));
    assert(!s.obrisi(5));
    assert(inorder(s).empty());
    assert(s.invarijanta_vazi());
}

void test_jedan_cvor()
{
    AVLStablo<int> s;
    assert(s.umetni(5));
    assert(!s.umetni(5));
    assert(s.velicina() == 1);
    assert(s.visina() == 0);
    assert(s.sadrzi(5));
    assert(s.invarijanta_vazi());

    assert(s.obrisi(5));
    assert(s.prazno());
    assert(s.visina() == -1);
}

// Cetiri slucaja na najmanjem mogucem stablu: tri kljuca daju lanac, a
// rotacija od njega pravi koren sa dva deteta.
void test_cetiri_slucaja()
{
    AVLStablo<int> ll, lr, rr, rl;
    napravi(ll, {3, 2, 1});
    napravi(lr, {3, 1, 2});
    napravi(rr, {1, 2, 3});
    napravi(rl, {1, 3, 2});

    for (const AVLStablo<int>* s : {&ll, &lr, &rr, &rl}) {
        assert(preorder(*s) == "2 1 3 ");
        assert(s->visina() == 1);
        assert(s->invarijanta_vazi());
    }
}

// Slike "LL rotacija na konkretnom stablu" i "LR rotacija na konkretnom
// stablu".
void test_primeri_rotacija()
{
    AVLStablo<int> ll;
    napravi(ll, {8, 4, 10, 2, 6});
    assert(po_nivoima(ll) == "8\n4 10\n2 6\n");
    ll.umetni(1);
    assert(preorder(ll) == "4 2 1 8 6 10 ");
    assert(ll.visina() == 2);
    assert(ll.invarijanta_vazi());

    AVLStablo<int> lr;
    napravi(lr, {8, 4, 10, 2, 6});
    lr.umetni(7);
    assert(preorder(lr) == "6 4 2 8 7 10 ");
    assert(inorder(lr) == "2 4 6 7 8 10 ");
    assert(lr.visina() == 2);
    assert(lr.invarijanta_vazi());

    // Simetricni slucajevi RR i RL.
    AVLStablo<int> rr;
    napravi(rr, {2, 1, 6, 4, 8});
    rr.umetni(9);
    assert(preorder(rr) == "6 2 1 4 8 9 ");
    assert(rr.invarijanta_vazi());

    AVLStablo<int> rl;
    napravi(rl, {2, 1, 6, 4, 8});
    rl.umetni(3);
    assert(preorder(rl) == "4 2 1 3 6 8 ");
    assert(rl.invarijanta_vazi());
}

// Slika "Umetanje kljuceva 1, 2, ..., 7 u rastucem redosledu".
void test_umetanje_rastuce()
{
    AVLStablo<int> s;
    const char* ocekivano[] = {
        "1 ", "1 2 ", "2 1 3 ", "2 1 3 4 ", "2 1 4 3 5 ",
        "4 2 1 3 5 6 ", "4 2 1 3 6 5 7 "
    };

    for (int x = 1; x <= 7; ++x) {
        s.umetni(x);
        assert(preorder(s) == ocekivano[x - 1]);
        assert(s.invarijanta_vazi());
    }
    assert(s.visina() == 2);

    // Rastuci redosled daje potpuno popunjeno stablo i za vece n.
    AVLStablo<int> veliko;
    const int n = (1 << 16) - 1;
    for (int x = 1; x <= n; ++x)
        veliko.umetni(x);
    assert(veliko.visina() == 15);
    assert(veliko.invarijanta_vazi());

    // Opadajuci redosled, pa brisanje svega od najmanjeg kljuca.
    AVLStablo<int> opadajuce;
    for (int x = 1000; x > 0; --x) {
        opadajuce.umetni(x);
        assert(visina_u_granicama(opadajuce));
    }
    assert(opadajuce.invarijanta_vazi());
    for (int x = 1; x <= 1000; ++x) {
        assert(opadajuce.obrisi(x));
        assert(visina_u_granicama(opadajuce));
    }
    assert(opadajuce.prazno());
}

// Slika "Brisanje lista 1 iz AVL stabla": dve rotacije na dva nivoa.
void test_brisanje_iz_glave()
{
    AVLStablo<int> s;
    napravi(s, {5, 2, 8, 1, 3, 6, 10, 4, 7, 9, 11, 12});
    assert(po_nivoima(s) == "5\n2 8\n1 3 6 10\n4 7 9 11\n12\n");
    assert(s.visina() == 4);
    assert(s.invarijanta_vazi());

    assert(s.obrisi(1));
    assert(po_nivoima(s) == "8\n5 10\n3 6 9 11\n2 4 7 12\n");
    assert(s.visina() == 3);
    assert(s.velicina() == 11);
    assert(s.invarijanta_vazi());
}

// Slucaj f(B) = 0, koji se javlja samo pri brisanju. Dovoljna je
// jednostruka rotacija, a visina podstabla ostaje ista kao pre brisanja.
void test_brisanje_faktor_nula()
{
    AVLStablo<int> s;
    napravi(s, {4, 2, 5, 1, 3});
    assert(s.visina() == 2);

    assert(s.obrisi(5));
    assert(preorder(s) == "2 1 4 3 ");
    assert(s.visina() == 2);
    assert(s.invarijanta_vazi());

    // Simetricno, sa desne strane.
    AVLStablo<int> d;
    napravi(d, {2, 1, 4, 3, 5});
    assert(d.obrisi(1));
    assert(preorder(d) == "4 2 3 5 ");
    assert(d.invarijanta_vazi());
}

// Brisanje cvora sa dva deteta: sledbenik se brise iz desnog podstabla,
// a ravnoteza se proverava i na putanji do njega.
void test_brisanje_dva_deteta()
{
    AVLStablo<int> s;
    napravi(s, {4, 2, 6, 1, 3, 5, 7});

    assert(s.obrisi(4));
    assert(preorder(s) == "5 2 1 3 6 7 ");
    assert(s.invarijanta_vazi());

    assert(s.obrisi(5));
    assert(s.obrisi(6));
    assert(preorder(s) == "2 1 7 3 ");
    assert(s.invarijanta_vazi());
}

// Nasumican niz operacija; std::set sluzi kao uzor.
void test_poredjenje_sa_uzorom()
{
    AVLStablo<int> s;
    std::set<int> uzor;

    for (int korak = 0; korak < 200000; ++korak) {
        int x = static_cast<int>(slucajan() % 2000);
        unsigned operacija = slucajan() % 3;

        if (operacija == 0)
            assert(s.umetni(x) == uzor.insert(x).second);
        else if (operacija == 1)
            assert(s.obrisi(x) == (uzor.erase(x) == 1));
        else
            assert(s.sadrzi(x) == (uzor.count(x) == 1));

        assert(s.velicina() == uzor.size());
        assert(visina_u_granicama(s));

        if (korak % 1000 == 0) {
            assert(s.invarijanta_vazi());

            std::ostringstream ocekivano;
            for (int y : uzor)
                ocekivano << y << ' ';
            assert(inorder(s) == ocekivano.str());
        }
    }
}

// Elementi koji nisu brojevi: porede se samo operatorom <.
void test_niske()
{
    AVLStablo<std::string> s;
    for (const char* rec : {"bukva", "breza", "hrast", "javor", "lipa", "smrca"})
        s.umetni(rec);

    std::ostringstream izlaz;
    s.ispisi_inorder(izlaz);
    assert(izlaz.str() == "breza bukva hrast javor lipa smrca ");
    assert(s.visina() == 2);
    assert(s.invarijanta_vazi());

    assert(s.obrisi("lipa"));
    assert(!s.sadrzi("lipa"));
    assert(s.velicina() == 5);
    assert(s.invarijanta_vazi());
}

int main()
{
    test_prazno_stablo();
    test_jedan_cvor();
    test_cetiri_slucaja();
    test_primeri_rotacija();
    test_umetanje_rastuce();
    test_brisanje_iz_glave();
    test_brisanje_faktor_nula();
    test_brisanje_dva_deteta();
    test_poredjenje_sa_uzorom();
    test_niske();

    std::cout << "Svi testovi su prosli.\n";
    return 0;
}
