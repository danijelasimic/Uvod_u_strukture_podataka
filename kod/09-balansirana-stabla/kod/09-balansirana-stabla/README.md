# Glava 9 — Balansirana stabla

Kod koji prati glavu 9 knjige *Uvod u strukture podataka*.

| Fajl | Sadržaj |
|---|---|
| [`avl_stablo.h`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/09-balansirana-stabla/avl_stablo.h) | Šablon klase `AVLStablo<T>`: rotacije, uravnoteženje, pretraga, umetanje i brisanje. |
| [`primer_avl.cpp`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/09-balansirana-stabla/primer_avl.cpp) | Primeri iz glave: LL i LR rotacija, umetanje ključeva $1, 2, \dots, 7$ i brisanje sa rotacijama na dva nivoa. |
| [`visina_avl.cpp`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/09-balansirana-stabla/visina_avl.cpp) | Eksperimentalna provera: visina i vreme izgradnje AVL stabla pri rastućem i slučajnom redosledu, do milion ključeva. |
| [`testovi_avl.cpp`](https://github.com/danijelasimic/Uvod_u_strukture_podataka/blob/main/kod/09-balansirana-stabla/testovi_avl.cpp) | Testovi klase `AVLStablo`, uključujući poređenje sa `std::set` i proveru sve tri invarijante. |

Folder je samostalan. Klasa `AVLStablo<T>` ne nasleđuje i ne koristi
`StabloPretrage<T>` iz glave 8, nego ponavlja delove koji se ne menjaju
(`sadrzi`, destruktor, obilasci), da bi se kod mogao čitati bez skakanja
između foldera.

## Šta je isto kao u knjizi, a šta je dodato

Polja čvora, pomoćne funkcije `visina`, `azuriraj_visinu` i
`faktor_ravnoteze`, rotacije, funkcija `uravnotezi` i umetanje prepisani su
iz glave bez izmena. Brisanje je u glavi samo opisano; ovde je napisano u
celini. Od brisanja u glavi 8 razlikuje se na isti način kao umetanje:
na povratku ka korenu poziva se `uravnotezi(cvor)`.

U slučaju kada čvor ima najviše jedno dete, `uravnotezi` se ne poziva.
Dete koje zauzima mesto obrisanog čvora koren je AVL stabla sa ispravnim
visinama, pa na tom mestu nema šta da se popravi; promena visine se
uravnotežuje tek kod roditelja, na povratku iz rekurzije.

Pored operacija iz glave, klasa ima:

| Funkcija | Značenje | Složenost |
|---|---|---|
| `prazno()` | da li je stablo prazno | $O(1)$ |
| `ispisi_inorder`, `ispisi_preorder` | rekurzivni infiksni i prefiksni obilazak | $O(n)$ |
| `ispisi_po_nivoima` | obilazak po nivoima, svaki nivo u jednom redu | $O(n)$ |
| `invarijanta_vazi()` | služi samo testovima | $O(n)$ |

Prefiksni obilazak je tu zbog testova: za stablo pretrage on jednoznačno
određuje oblik stabla, pa se jednim poređenjem niski proverava da li je
rotacija dala baš stablo sa slike.

## Provera invarijanti

AVL stablo ima tri invarijante: uređenost stabla pretrage, uslov
ravnoteže $|f(u)| \le 1$ i ispravnost polja `visina`. Funkcija
`invarijanta_vazi()` proverava sve tri u svakom čvoru. Uređenost se
proverava granicama koje se prenose naniže, kao u glavi 8. Za polje
`visina` dovoljno je proveriti da je jednako $1 + \max(h_L, h_D)$, gde se
$h_L$ i $h_D$ čitaju iz dece: provera se izvodi odozdo naviše, pa su visine
dece već proverene.

Testovi posle svake nasumične operacije proveravaju i granicu iz teoreme,
$h \le 2\log_2 n$.

## Visina u praksi

Program `visina_avl` gradi AVL stablo od istih ključeva u dva redosleda:

```
        n  log2 n  2 log2 n | rastuci h        ms | slucajni h        ms
     1000    10.0      19.9 |         9      0.06 |         11      0.08
     4000    12.0      23.9 |        11      0.26 |         13      0.42
    16000    14.0      27.9 |        13      1.08 |         16      2.14
    64000    16.0      31.9 |        15      4.49 |         18     12.63
   256000    18.0      35.9 |        17     24.49 |         21    101.15
  1024000    20.0      39.9 |        19    104.96 |         23    819.87
```

(Prikazan je svaki drugi red.) Pri rastućem redosledu, koji je u glavi 8
davao lanac visine $n-1$, AVL stablo je potpuno popunjeno, kao u primeru sa
ključevima $1, \dots, 7$ iz glave. Pri slučajnom redosledu visina je nešto
veća, ali daleko ispod granice $2\log_2 n$. Stvarna najveća visina AVL
stabla je oko $1{,}44\log_2 n$; granica iz teoreme je grublja, ali je njen
dokaz mnogo kraći.

Sa milion ključeva u rastućem redosledu program radi bez problema, dok bi
se stablo pretrage iz glave 8 srušilo zbog prekoračenja steka. Rekurzija
nije nestala, ali joj je dubina sada oko $20$.

Primetno je i da je slučajni redosled sporiji od rastućeg, iako je visina
skoro ista. Razlog nije u broju koraka, nego u memoriji: pri rastućem
redosledu uzastopna umetanja prolaze kroz iste čvorove na desnoj ivici
stabla, pa su ti čvorovi u kešu, a pri slučajnom svaka putanja vodi kroz
drugi deo memorije. Isti efekat opisan je u glavi 4, pri poređenju liste i
dinamičkog niza. (Vremena zavise od računara; odnos između redova je ono
što je važno.)

## Prevođenje

Potreban je prevodilac koji podržava C++17, na primer:

```
g++ -std=c++17 -Wall -Wextra -pedantic testovi_avl.cpp -o testovi_avl
g++ -std=c++17 -Wall -Wextra -pedantic primer_avl.cpp -o primer_avl
g++ -std=c++17 -O2 -Wall -Wextra -pedantic visina_avl.cpp -o visina_avl
```

Testovi se oslanjaju na `assert`, pa se treba biti pažljiv ako se **prevodi
sa `-DNDEBUG`** — tada se sve provere uklanjaju i program „prolazi“ bez
ikakve provere.

## Vežbe

1. U funkciji `uravnotezi` zamenite uslov `faktor_ravnoteze(cvor->levo) < 0`
   uslovom `<= 0` (i simetrično za desnu stranu). Najpre padaju dva mala
   testa brisanja, jer stablo dobija drugačiji oblik, iako je u njima i
   dalje AVL stablo. Isključite ih: test sa `std::set` tada otkriva da
   uslov ravnoteže više ne važi. Na slici LR slučaja iz glave pretpostavite
   $f(B) = 0$, odnosno da $T_1$ i podstablo sa korenom $C$ imaju istu
   visinu $h+1$, i izračunajte faktor ravnoteže čvora $B$ posle dvostruke
   rotacije.
2. Dodajte u klasu brojač rotacija. Proverite eksperimentalno da pri
   umetanju nikada nije potrebno više od jedne korekcije (jednostruke ili
   dvostruke rotacije). Zatim napravite Fibonačijevo stablo $T_h$ iz glave
   i pronađite list čije brisanje izaziva rotacije na što više nivoa.
3. Napišite funkciju koja za dato $h$ gradi Fibonačijevo stablo $T_h$
   umetanjem ključeva u pogodnom redosledu, bez ijedne rotacije. Proverite
   da je broj čvorova jednak $n_h$ iz rekurentne veze
   $n_h = 1 + n_{h-1} + n_{h-2}$.
4. Napravite klasu `AVLMapa<K, V>` u kojoj čvor uz ključ čuva i vrednost,
   sa operacijama `umetni(k, v)`, `obrisi(k)` i `nadji(k)`, gde `nadji`
   vraća pokazivač na vrednost ili `nullptr`. Koje se funkcije iz
   `AVLStablo<T>` menjaju, a koje ostaju iste?
5. Napišite metodu `ispisi_opseg(a, b)` koja ispisuje, u rastućem
   redosledu, sve elemente $x$ za koje važi $a \le x \le b$. Rešenje treba
   da radi u vremenu $O(\log n + m)$, gde je $m$ broj ispisanih elemenata.
   Uporedite ga sa `std::set::lower_bound` i `upper_bound`.

## Zašto nema `.cpp` fajla za klasu

`AVLStablo` je šablon, pa se, kao i `DinamickiNiz` iz glave 3, čitava
implementacija nalazi u zaglavlju. Objašnjenje je u `README.md` za glavu 3.
