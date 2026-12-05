// Primeri iz glave 9: LL i LR rotacija na konkretnom stablu, umetanje
// kljuceva 1, 2, ..., 7 u rastucem redosledu i brisanje lista 1 koje
// zahteva rotacije na dva nivoa. Stabla se ispisuju po nivoima.
//
// Prevodjenje:  g++ -std=c++17 -Wall -Wextra primer_avl.cpp -o primer_avl
// Izlaz:
//   LL primer, pre umetanja kljuca 1:
//   8
//   4 10
//   2 6
//   posle umetanja (rotacija udesno oko 8):
//   4
//   2 8
//   1 6 10
//
//   LR primer, posle umetanja kljuca 7 (ulevo oko 4, udesno oko 8):
//   6
//   4 8
//   2 7 10
//
//   umetanje 1, 2, ..., 7:
//   posle 1: 1                        visina 0
//   posle 2: 1 | 2                    visina 1
//   posle 3: 2 | 1 3                  visina 1
//   posle 4: 2 | 1 3 | 4              visina 2
//   posle 5: 2 | 1 4 | 3 5            visina 2
//   posle 6: 4 | 2 5 | 1 3 6          visina 2
//   posle 7: 4 | 2 6 | 1 3 5 7        visina 2
//
//   brisanje lista 1, polazno stablo (visina 4):
//   5
//   2 8
//   1 3 6 10
//   4 7 9 11
//   12
//   posle brisanja (visina 3):
//   8
//   5 10
//   3 6 9 11
//   2 4 7 12
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#include "avl_stablo.h"

// Stablo po nivoima u jednom redu, nivoi razdvojeni znakom |.
std::string u_jednom_redu(const AVLStablo<int>& stablo)
{
    std::ostringstream nivoi;
    stablo.ispisi_po_nivoima(nivoi);

    std::string rezultat = nivoi.str();
    rezultat.pop_back();    // poslednji '\n'

    std::string::size_type i;
    while ((i = rezultat.find('\n')) != std::string::npos)
        rezultat.replace(i, 1, " | ");
    return rezultat;
}

int main()
{
    // Slika "LL rotacija na konkretnom stablu". Kljucevi se umecu redom
    // po nivoima, pa nijedno od ovih umetanja ne zahteva rotaciju.
    AVLStablo<int> ll;
    for (int x : {8, 4, 10, 2, 6})
        ll.umetni(x);

    std::cout << "LL primer, pre umetanja kljuca 1:\n";
    ll.ispisi_po_nivoima(std::cout);
    ll.umetni(1);
    std::cout << "posle umetanja (rotacija udesno oko 8):\n";
    ll.ispisi_po_nivoima(std::cout);

    // Slika "LR rotacija na konkretnom stablu": isto polazno stablo, ali
    // novi kljuc 7 zavrsava desno od cvora 6.
    AVLStablo<int> lr;
    for (int x : {8, 4, 10, 2, 6})
        lr.umetni(x);
    lr.umetni(7);
    std::cout << "\nLR primer, posle umetanja kljuca 7"
                 " (ulevo oko 4, udesno oko 8):\n";
    lr.ispisi_po_nivoima(std::cout);

    // Slika "Umetanje kljuceva 1, 2, ..., 7 u rastucem redosledu".
    // Isti redosled u stablu pretrage iz glave 8 daje lanac visine 6.
    AVLStablo<int> rastuci;
    std::cout << "\numetanje 1, 2, ..., 7:\n";
    for (int x = 1; x <= 7; ++x) {
        rastuci.umetni(x);
        std::cout << "posle " << x << ": " << std::left << std::setw(25)
                  << u_jednom_redu(rastuci) << "visina "
                  << rastuci.visina() << '\n';
    }

    // Slika "Brisanje lista 1 iz AVL stabla". Ovim redosledom stablo se
    // gradi bez ijedne rotacije. Posle brisanja izvodi se rotacija ulevo
    // oko cvora 2, a zatim jos jedna, oko korena 5.
    AVLStablo<int> brisanje;
    for (int x : {5, 2, 8, 1, 3, 6, 10, 4, 7, 9, 11, 12})
        brisanje.umetni(x);

    std::cout << "\nbrisanje lista 1, polazno stablo (visina "
              << brisanje.visina() << "):\n";
    brisanje.ispisi_po_nivoima(std::cout);
    brisanje.obrisi(1);
    std::cout << "posle brisanja (visina " << brisanje.visina() << "):\n";
    brisanje.ispisi_po_nivoima(std::cout);

    return 0;
}
