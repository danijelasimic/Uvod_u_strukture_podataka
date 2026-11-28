# Glava 8 — Binarna stabla pretrage

Kod koji prati glavu 8 knjige *Uvod u strukture podataka*.

| Fajl | Sadržaj |
|---|---|
| [`stablo_pretrage.h`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/08-stabla-pretrage/stablo_pretrage.h) | Šablon klase `StabloPretrage<T>`: pretraga, umetanje, brisanje, visina i svi obilasci iz glave. |
| [`primer_stablo.cpp`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/08-stabla-pretrage/primer_stablo.cpp) | Primeri iz glave: stablo sa korenom 8, četiri obilaska, tri slučaja brisanja i dva stabla sa istim ključevima. |
| [`degenerisano_stablo.cpp`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/08-stabla-pretrage/degenerisano_stablo.cpp) | Eksperimentalna provera: visina i vreme izgradnje stabla pri rastućem i slučajnom redosledu umetanja. |
| [`testovi_stablo.cpp`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/08-stabla-pretrage/testovi_stablo.cpp) | Testovi klase `StabloPretrage`, uključujući poređenje sa `std::set` i proveru invarijante. |

Folder je samostalan: stablo ne koristi nijednu klasu iz ranijih glava, a
iterativni obilasci koriste `std::stack` i `std::queue`.

## Operacije koje nisu u knjizi

Klasa ima sve operacije iz glave. Pored njih:

| Funkcija | Značenje | Složenost |
|---|---|---|
| `prazno()` | da li je stablo prazno | $O(1)$ |
| `ispisi_preorder`, `ispisi_postorder` | rekurzivni prefiksni i postfiksni obilazak | $O(n)$ |
| `ispisi_postorder_iterativno` | postfiksni obilazak pomoću eksplicitnog steka | $O(n)$ |
| `invarijanta_vazi()` | služi samo testovima | $O(n)$ |

U glavi je prikazan samo rekurzivni infiksni obilazak, a za prefiksni je
rečeno da nastaje premeštanjem ispisa ispred prvog poziva. Ovde su sva tri
napisana, da bi se videlo da se razlikuju samo u tom jednom redu.

Iterativni postfiksni obilazak glava samo pominje. On je infiksni obilazak
u kome čvor sa vrha steka ne sme da se ispiše dok nije obiđeno i njegovo
desno podstablo. Da bi se to znalo, pamti se poslednji ispisani čvor: ako je
to desno dete čvora sa vrha, desno podstablo je završeno.

## Provera invarijante

Funkcija `invarijanta_vazi()` ne proverava samo parove roditelj -- dete,
jer to nije dovoljno (slika o invarijanti u glavi). Rekurzivnoj pomoćnoj
funkciji prosleđuju se donja i gornja granica za ključeve podstabla. Pri
prelasku ulevo ključ tekućeg čvora postaje nova gornja granica, a pri
prelasku udesno nova donja. Granice su date kao pokazivači, a `nullptr`
znači da granice nema, pa provera radi za svaki tip `T`, a ne samo za
brojeve.

## Rekurzija i degenerisano stablo

Umetanje, brisanje, rekurzivni obilasci, `visina()` i destruktor imaju po
jedan aktivan poziv za svaki čvor na putanji, pa je dubina rekurzije jednaka
visini stabla. Program `degenerisano_stablo` to pokazuje na delu:

```
       n   log2 n |  rastuci h         ms | slucajni h         ms
    1000     10.0 |        999       0.92 |         24       0.08
    2000     11.0 |       1999       3.65 |         23       0.17
    4000     12.0 |       3999      15.37 |         27       0.34
    8000     13.0 |       7999      50.95 |         26       0.74
   16000     14.0 |      15999     207.54 |         34       1.80
   32000     15.0 |      31999     856.31 |         33       4.26
```

Pri rastućem redosledu visina je $n-1$, a vreme izgradnje raste oko četiri
puta kada se $n$ udvostruči, što odgovara ceni $n(n-1)/2$ iz glave. Pri
slučajnom redosledu visina ostaje mali umnožak od $\log_2 n$. (Vremena
zavise od računara; odnos između redova je ono što je važno.)

Najveće $n$ u programu je namerno $32\,000$. Sa milion ključeva u rastućem
redosledu rekurzivno umetanje bi se srušilo zbog prekoračenja steka, baš
kao rekurzija nad listom u glavi 5. Isto važi i za destruktor: i stablo
koje je nekako izgrađeno bez rekurzije, ako ima oblik lanca od milion
čvorova, rušilo bi program pri uništavanju. Rešenje nije u pisanju
iterativnih verzija svih operacija, nego u održavanju male visine, čime se
bavi glava o balansiranim stablima.

## Prevođenje

Potreban je prevodilac koji podržava C++17, na primer:

```
g++ -std=c++17 -Wall -Wextra -pedantic testovi_stablo.cpp -o testovi_stablo
g++ -std=c++17 -Wall -Wextra -pedantic primer_stablo.cpp -o primer_stablo
g++ -std=c++17 -O2 -Wall -Wextra -pedantic degenerisano_stablo.cpp -o degenerisano_stablo
```

Testovi se oslanjaju na `assert`, pa se treba biti pažljiv ako se **prevodi
sa `-DNDEBUG`** — tada se sve provere uklanjaju i program „prolazi“ bez
ikakve provere.

## Vežbe

1. U funkciji `obrisi` zamenite sledbenika prethodnikom, najvećim ključem
   levog podstabla. Koji testovi iz `test_brisanje_iz_glave` padaju i
   zašto? Ispravite očekivane vrednosti i proverite da test sa `std::set`
   i dalje prolazi.
2. Napišite iterativnu verziju metode `umetni`, bez reference na
   pokazivač. Šta sada mora da se pamti tokom spuštanja? Koje bi operacije
   klase i dalje mogle da sruše program nad lancem od milion čvorova?
3. Napišite metode `najmanji()` i `najveci()` koje vraćaju najmanji i
   najveći element skupa. Kolika im je složenost u stablu visine $h$?
4. Napišite metodu `broj_u_intervalu(a, b)` koja vraća broj elemenata $x$
   za koje važi $a \le x \le b$. Rešenje ne sme da obilazi podstabla za
   koja invarijanta garantuje da ne sadrže nijedan takav element.
5. Napravite klasu `Iterator` koja čuva stek iz iterativnog infiksnog
   obilaska i ima operacije `ima_sledeci()` i `sledeci()`, tako da se
   elementi skupa dobijaju jedan po jedan, u rastućem redosledu. Koliko
   dodatne memorije zauzima jedan iterator?

## Zašto nema `.cpp` fajla za klasu

`StabloPretrage` je šablon, pa se, kao i `DinamickiNiz` iz glave 3, čitava
implementacija nalazi u zaglavlju. Objašnjenje je u `README.md` za glavu 3.
