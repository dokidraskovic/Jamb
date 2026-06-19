# Jamb - Konzolna igra kockicama u C-u

Konzolna implementacija klasične igre Jamb, napisana u C-u. Igrač baca 5 kockica do 3 puta po potezu i popunjava talon kroz tri kolone prema različitim pravilima popunjavanja.

## Tok igre

U svakom potezu igrač:
1. Baca svih 5 kockica
2. Po želji ponovo baca deo kockica (još do 2 puta)
3. Upisuje rezultat u jedno od dostupnih polja talona

Igra se završava kada su sva polja talona popunjena.

## Kolone

| Kolona | Pravilo |
|--------|---------|
| **Na dole** | Popunjava se od reda 1 naniže, redom |
| **Na gore** | Popunjava se od Jamba naviše, redom |
| **Ručna** | Bilo koji red može se popuniti slobodno, dostupno samo pri prvom bacanju |

## Kategorije bodovanja

| Red | Opis | Bodovi |
|-----|------|--------|
| 1-6 | Zbir kockica sa datom vrednošću | Zbir odgovarajućih kockica |
| S | Zbir redova 1-6 | Računa se automatski |
| Kenta | Skala (svih 5 različitih vrednosti) | 66 / 56 / 46 zavisno od broja bacanja |
| Ful | Pun dom (par + trojka) | 3×(trojka) + 2×(par) + 30 |
| Poker | Četiri iste kockice | 4×(vrednost) + 40 |
| Jamb | Pet istih kockica | 5×(vrednost) + 50 |

## Strukture podataka

Talon se interno čuva u dva različita oblika zavisno od broja popunjenih polja:

- **Retka matrica (CSC format)** - koristi se kada je popunjeno 14 ili manje polja. Čuva samo neprazne ćelije kroz nizove pokazivača kolona (`c`), indeksa redova (`r`) i vrednosti (`v`), sa dinamičkom alokacijom memorije pomoću `realloc`.
- **Obična 2D matrica** - automatski se koristi kada se popuni više od 14 polja, pri čemu se retka matrica konvertuje u standardni `int[11][3]` niz radi jednostavnijeg pristupa.

## Generisanje slučajnih brojeva

Kockice se generišu pomoću **linearnog kongruencijalnog generatora (LCG)**:

```
rand = aR * rand + cR (mod mR)
```

Početna vrednost (seed) se inicijalizuje pomoću `GetCurrentProcessId()` iz `Windows.h`, čime se obezbeđuju različiti rezultati pri svakom pokretanju.

## Pokretanje

### Zahtevi
- Windows operativni sistem
- Visual Studio (preporučuje se 2022)

### Koraci
1. Otvori `jamb_pravi.sln` u Visual Studio-u
2. Kompajliraj projekat (`Ctrl+Shift+B`)
3. Pokreni sa `Ctrl+F5`

### Opcije menija
```
1. Napravi prazan talon za igru
2. Ispiši talon uz ispis trenutnog broja bodova
3. Odigraj jedan potez bacanjem kockica
4. Kraj igre
```

## Struktura projekta

```
jamb_pravi/
├── jamb_pravi.sln
└── jamb_pravi/
    └── Source.c        # Sva logika igre
```

## Predmet

Proceduralno programiranje - Elektrotehnički fakultet, Univerzitet u Beogradu
