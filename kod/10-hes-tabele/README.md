# Glava 10 -- Heš-tabele

| Fajl | Sadržaj |
|---|---|
| `hes_tabela.cpp` | heš-tabela sa odvojenim ulančavanjem (`HesTabela`), uključujući proširivanje; kod iz knjige uz primer upotrebe |
| `otvoreno_adresiranje.cpp` | heš-tabela sa otvorenim adresiranjem i linearnim ispitivanjem (`HesTabelaOA`): pretraga, umetanje, brisanje sa mrtvim slotovima, proširivanje i uklanjanje mrtvih slotova |
| `hes_funkcije.cpp` | polinomsko heširanje niski, množenje i šiftovanje, eksperiment sa raspodelom ključeva za $h(x) = x \bmod 50$ |

Svaki fajl je samostalan program:

    g++ -std=c++17 -Wall hes_tabela.cpp -o hes_tabela
    ./hes_tabela

Primeri u funkcijama `main` koriste iste ključeve (JMBG) kao slike u knjizi, pa
se ispis može uporediti sa slikama 10-04 do 10-07. Raspored po slotovima
odgovara slikama kada `std::hash` za cele brojeve vraća sam broj, kao u
biblioteci kompajlera GCC.
