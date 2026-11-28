// Primeri iz glave 8: stablo sa slike "Binarno stablo sa korenom 8",
// cetiri obilaska, pretraga, umetanje postojeceg kljuca i tri slucaja
// brisanja.
//
// Prevodjenje:  g++ -std=c++17 -Wall -Wextra primer_stablo.cpp -o primer_stablo
// Izlaz:
//   velicina = 8, visina = 3
//   prefiksni:  8 3 1 6 4 7 10 14
//   infiksni:   1 3 4 6 7 8 10 14
//   postfiksni: 1 4 7 6 3 14 10 8
//   po nivoima:
//   8
//   3 10
//   1 6 14
//   4 7
//   sadrzi(7) = da, sadrzi(9) = ne
//   umetni(6) = ne, velicina = 8
//
//   (a) brisanje lista 7:
//   8
//   3 10
//   1 6 14
//   4
//
//   (b) brisanje cvora 10, sa jednim detetom:
//   8
//   3 14
//   1 6
//   4 7
//
//   (c) brisanje korena 8, sa dva deteta:
//   10
//   3 14
//   1 6
//   4 7
//
//   redosled 4 2 6 1 3 5 7: visina = 2
//   redosled 1 2 ... 7:     visina = 6
#include <iostream>

#include "stablo_pretrage.h"

// Redosled umetanja kojim nastaje stablo sa slike u glavi.
void napravi_primer(StabloPretrage<int>& stablo)
{
    for (int x : {8, 3, 10, 1, 6, 14, 4, 7})
        stablo.umetni(x);
}

void prikazi_brisanje(const char* opis, int kljuc)
{
    StabloPretrage<int> stablo;
    napravi_primer(stablo);
    stablo.obrisi(kljuc);

    std::cout << '\n' << opis << ":\n";
    stablo.ispisi_po_nivoima(std::cout);
}

int main()
{
    StabloPretrage<int> stablo;
    napravi_primer(stablo);

    std::cout << "velicina = " << stablo.velicina()
              << ", visina = " << stablo.visina() << '\n';

    std::cout << "prefiksni:  ";
    stablo.ispisi_preorder(std::cout);
    std::cout << "\ninfiksni:   ";
    stablo.ispisi_inorder(std::cout);
    std::cout << "\npostfiksni: ";
    stablo.ispisi_postorder(std::cout);
    std::cout << "\npo nivoima:\n";
    stablo.ispisi_po_nivoima(std::cout);

    std::cout << "sadrzi(7) = " << (stablo.sadrzi(7) ? "da" : "ne")
              << ", sadrzi(9) = " << (stablo.sadrzi(9) ? "da" : "ne") << '\n';

    // Skup cuva najvise jedan od jednakih elemenata.
    bool dodat = stablo.umetni(6);
    std::cout << "umetni(6) = " << (dodat ? "da" : "ne")
              << ", velicina = " << stablo.velicina() << '\n';

    // Tri slucaja sa slike o brisanju; svaki polazi od istog stabla.
    prikazi_brisanje("(a) brisanje lista 7", 7);
    prikazi_brisanje("(b) brisanje cvora 10, sa jednim detetom", 10);
    prikazi_brisanje("(c) brisanje korena 8, sa dva deteta", 8);

    // Isti kljucevi, razlicit redosled umetanja (slika o degenerisanom
    // stablu).
    StabloPretrage<int> balansirano, lanac;
    for (int x : {4, 2, 6, 1, 3, 5, 7})
        balansirano.umetni(x);
    for (int x = 1; x <= 7; ++x)
        lanac.umetni(x);

    std::cout << "\nredosled 4 2 6 1 3 5 7: visina = " << balansirano.visina()
              << "\nredosled 1 2 ... 7:     visina = " << lanac.visina() << '\n';

    return 0;
}
