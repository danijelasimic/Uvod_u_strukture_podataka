// Testovi klase StabloPretrage.
//
// Testovi se oslanjaju na assert, pa program ne treba prevoditi
// sa definisanim makroom NDEBUG.

#include "stablo_pretrage.h"

#include <cassert>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// Jednostavan generator pseudoslucajnih brojeva, isti na svim sistemima.
unsigned seme = 12345;

unsigned slucajan()
{
    seme = seme * 1103515245u + 12345u;
    return seme >> 16;
}

void napravi_primer(StabloPretrage<int>& stablo)
{
    for (int x : {8, 3, 10, 1, 6, 14, 4, 7})
        stablo.umetni(x);
}

std::string preorder(const StabloPretrage<int>& s)
{
    std::ostringstream izlaz;
    s.ispisi_preorder(izlaz);
    return izlaz.str();
}

std::string inorder(const StabloPretrage<int>& s)
{
    std::ostringstream izlaz;
    s.ispisi_inorder(izlaz);
    return izlaz.str();
}

std::string postorder(const StabloPretrage<int>& s)
{
    std::ostringstream izlaz;
    s.ispisi_postorder(izlaz);
    return izlaz.str();
}

std::string po_nivoima(const StabloPretrage<int>& s)
{
    std::ostringstream izlaz;
    s.ispisi_po_nivoima(izlaz);
    return izlaz.str();
}

// Iterativni obilasci moraju dati isto sto i rekurzivni.
void proveri_iterativne(const StabloPretrage<int>& s)
{
    std::ostringstream pre, in, post;
    s.ispisi_preorder_iterativno(pre);
    s.ispisi_inorder_iterativno(in);
    s.ispisi_postorder_iterativno(post);

    assert(pre.str() == preorder(s));
    assert(in.str() == inorder(s));
    assert(post.str() == postorder(s));
}

void test_prazno_stablo()
{
    StabloPretrage<int> s;
    assert(s.prazno());
    assert(s.velicina() == 0);
    assert(s.visina() == -1);
    assert(!s.sadrzi(5));
    assert(!s.obrisi(5));
    assert(inorder(s).empty());
    assert(po_nivoima(s).empty());
    proveri_iterativne(s);
}

void test_jedan_cvor()
{
    StabloPretrage<int> s;
    assert(s.umetni(5));
    assert(!s.umetni(5));
    assert(s.velicina() == 1);
    assert(s.visina() == 0);
    assert(s.sadrzi(5));

    // Brisanje korena koji je ujedno i list.
    assert(s.obrisi(5));
    assert(s.prazno());
    assert(s.visina() == -1);
}

void test_primer_iz_glave()
{
    StabloPretrage<int> s;
    napravi_primer(s);

    assert(s.velicina() == 8);
    assert(s.visina() == 3);
    assert(s.invarijanta_vazi());

    // Tabela obilazaka na kraju odeljka "Obilasci stabla".
    assert(preorder(s) == "8 3 1 6 4 7 10 14 ");
    assert(inorder(s) == "1 3 4 6 7 8 10 14 ");
    assert(postorder(s) == "1 4 7 6 3 14 10 8 ");
    assert(po_nivoima(s) == "8\n3 10\n1 6 14\n4 7\n");
    proveri_iterativne(s);

    for (int x : {1, 3, 4, 6, 7, 8, 10, 14})
        assert(s.sadrzi(x));
    for (int x : {0, 2, 5, 9, 11, 15})
        assert(!s.sadrzi(x));

    assert(!s.umetni(6));
    assert(s.velicina() == 8);
}

// Tri slucaja sa slike o brisanju.
void test_brisanje_iz_glave()
{
    {
        StabloPretrage<int> s;
        napravi_primer(s);
        assert(s.obrisi(7));
        assert(po_nivoima(s) == "8\n3 10\n1 6 14\n4\n");
        assert(s.velicina() == 7);
    }
    {
        StabloPretrage<int> s;
        napravi_primer(s);
        assert(s.obrisi(10));
        assert(po_nivoima(s) == "8\n3 14\n1 6\n4 7\n");
    }
    {
        StabloPretrage<int> s;
        napravi_primer(s);
        assert(s.obrisi(8));
        assert(po_nivoima(s) == "10\n3 14\n1 6\n4 7\n");
        assert(s.invarijanta_vazi());
    }
    {
        // Sledbenik ima desno dete: brise se 3, sledbenik je 4.
        StabloPretrage<int> s;
        napravi_primer(s);
        s.umetni(5);
        assert(s.obrisi(3));
        assert(po_nivoima(s) == "8\n4 10\n1 6 14\n5 7\n");
        assert(s.invarijanta_vazi());
    }
}

// Visine sa slike o degenerisanom stablu.
void test_visina()
{
    StabloPretrage<int> balansirano, lanac;
    for (int x : {4, 2, 6, 1, 3, 5, 7})
        balansirano.umetni(x);
    for (int x = 1; x <= 7; ++x)
        lanac.umetni(x);

    assert(balansirano.visina() == 2);
    assert(lanac.visina() == 6);
    assert(inorder(balansirano) == inorder(lanac));
    proveri_iterativne(lanac);

    // Lanac ulevo, pa brisanje svega od korena.
    StabloPretrage<int> levi;
    for (int x = 100; x > 0; --x)
        levi.umetni(x);
    assert(levi.visina() == 99);
    for (int x = 100; x > 0; --x) {
        assert(levi.obrisi(x));
        assert(levi.invarijanta_vazi());
    }
    assert(levi.prazno());
}

// Nasumican niz operacija; std::set sluzi kao uzor.
void test_poredjenje_sa_uzorom()
{
    StabloPretrage<int> s;
    std::set<int> uzor;

    for (int korak = 0; korak < 200000; ++korak) {
        int x = static_cast<int>(slucajan() % 500);
        unsigned operacija = slucajan() % 3;

        if (operacija == 0)
            assert(s.umetni(x) == uzor.insert(x).second);
        else if (operacija == 1)
            assert(s.obrisi(x) == (uzor.erase(x) == 1));
        else
            assert(s.sadrzi(x) == (uzor.count(x) == 1));

        assert(s.velicina() == uzor.size());

        if (korak % 1000 == 0) {
            assert(s.invarijanta_vazi());

            std::ostringstream ocekivano;
            for (int y : uzor)
                ocekivano << y << ' ';
            assert(inorder(s) == ocekivano.str());
            proveri_iterativne(s);
        }
    }
}

// Elementi koji nisu brojevi: porede se samo operatorom <.
void test_niske()
{
    StabloPretrage<std::string> s;
    for (const char* rec : {"lipa", "breza", "javor", "hrast", "bukva"})
        s.umetni(rec);

    std::ostringstream izlaz;
    s.ispisi_inorder(izlaz);
    assert(izlaz.str() == "breza bukva hrast javor lipa ");

    assert(s.obrisi("lipa"));
    assert(!s.sadrzi("lipa"));
    assert(s.velicina() == 4);
}

int main()
{
    test_prazno_stablo();
    test_jedan_cvor();
    test_primer_iz_glave();
    test_brisanje_iz_glave();
    test_visina();
    test_poredjenje_sa_uzorom();
    test_niske();

    std::cout << "Svi testovi su prosli.\n";
    return 0;
}
