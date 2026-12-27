# Glava 11 -- Napredne strukture podataka

Svaki fajl je samostalan program (C++17) sa primerom upotrebe u funkciji `main`:

```
g++ -std=c++17 -Wall -Wextra -pedantic skip_lista.cpp -o skip_lista
g++ -std=c++17 -Wall -Wextra -pedantic b_stablo.cpp -o b_stablo
g++ -std=c++17 -Wall -Wextra -pedantic blumov_filter.cpp -o blumov_filter
```

## `skip_lista.cpp`

Skip-lista kao uređeni skup (`SkipLista<T>`): pretraga, umetanje, brisanje,
ispis po nivoima. Funkcije `sadrzi` i `umetni_sa_visinom` odgovaraju
listinzima `sadrzi` i `umetni` iz knjige. Razlika je samo u tome što se
visina novog čvora ovde prosleđuje kao argument, a `umetni(x)` je bira
slučajno i poziva `umetni_sa_visinom`. Tako primer u `main` može da napravi
tačno listu sa slika iz knjige.

Primer u `main`:

1. pravi listu sa slike 11-02 i ispisuje je po nivoima;
2. traži elemente 12 i 17;
3. umeće 17 visine 2 (slika 11-03);
4. briše 6, pa visina liste pada sa 4 na 3;
5. umeće 100000 slučajnih brojeva i ispisuje visinu liste uz $\log_2 n$.

Tip `T` mora imati operator `<` i podrazumevani konstruktor (zbog polja
`podatak` u početnom čvoru).

## `b_stablo.cpp`

B-stablo minimalnog stepena $t$ kao uređeni skup (`BStablo<T>`): pretraga,
umetanje sa deljenjem unapred, brisanje, visina i ispis po nivoima. Funkcije
`sadrzi` i `podeli_dete` iste su kao u knjizi.

Brisanje radi „unapred“, kao umetanje: pri silasku se obezbeđuje da svaki
čvor u koji se prelazi ima bar $t$ ključeva (pozajmljivanjem od brata ili
spajanjem dva brata), pa se brisanje izvodi u jednom prolazu nadole. Ključ iz
unutrašnjeg čvora zamenjuje se prethodnikom ili sledbenikom.

Primer u `main` (sa $t = 3$):

1. umeće ključeve iz knjige i ispisuje stanja sa slika 11-05, 11-04 i 11-06;
2. traži ključeve 30 i 13;
3. briše 26 iz korena (koren se spaja sa decom i visina pada sa 2 na 1),
   pa 3, 6 i 9 iz listova;
4. umeće milion slučajnih ključeva sa $t = 128$ i ispisuje visinu stabla (2).

Tip `T` mora imati operator `<` i podrazumevani konstruktor.

## `blumov_filter.cpp`

Blumov filter (`BlumovFilter<T>`): umetanje i provera pripadnosti
(`mozda_sadrzi`). Konstruktor prima očekivani broj elemenata $n$ i željenu
verovatnoću greške $p$ i računa $m = \lceil -n \ln p / (\ln 2)^2 \rceil$ i
$k = \mathrm{round}((m/n) \ln 2)$. Heš-funkcije se dobijaju dvostrukim
heširanjem, $h_i(x) = (g_1(x) + i \cdot g_2(x)) \bmod m$, gde je $g_2$
neparan (dakle različit od nule). Bitovi se čuvaju u `std::vector<bool>`.

Primer u `main` (sa $n = 100000$, $p = 1\,\%$):

1. ispisuje $m$ (oko 9,6 bita po elementu) i $k = 7$;
2. umeće $n$ parnih brojeva i proverava da nema lažno negativnih odgovora;
3. proverava milion neparnih brojeva i ispisuje izmerenu učestalost lažno
   pozitivnih odgovora (oko 1 %);
4. umeće još $2n$ elemenata i pokazuje koliko greška poraste kada se filter
   prepuni.
