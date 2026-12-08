---
author: Robert Cedzo
lang: slovak
---

\pagebreak

# Návrh aplikácie
Aplikacia sluzi na spracovanie volebnych vysledkov do Poslaneckej snemovne Parlamentu CR 2025. 
Pouzivatel moze na zaklade zadanych kriterii filtrovat obce, prehliadat hierarchiu uzemnych 
jednotiek, vyhladavat jednotky podla nazvu a triedit vyfiltrovane data.

Aplikacia sa sklada z nasledujucich hlavnych casti:
- **Nacitavanie dat** – trieda `Loader` nacitava data zo suborov pscoco.csv, strany.csv, 
  pst4p.csv a cnumnuts.csv. Obce uklada do `std::vector<TerritorialUnit>`.
- **Hierarchia** – uzemne jednotky su organizovane v hierarchii pomocou 
  `MultiWayExplicitHierarchy` z kniznice libds.
- **Hash tabulky** – pre rychle vyhladavanie su pouzite tri hash tabulky 
  (`DuplicateIgnoringHashTable`) pre kraje, okresy a obce.
- **Univerzalny algoritmus** – `process()` umoznuje filtrovanie a spracovanie dat pomocou 
  predikatu a procesora zadanych ako lambda funkcie.
- **Triedenie** – trieda `HeapSort` implementuje triedenie so zlozitostou O(n log n).

## UML
![UML diagram tried](img/UML-diagram1.png "UML diagram tried aplikacie"){ width=100% }
Aplikacia sa sklada z nasledujucich suborov:
- **District.hpp/cpp** – reprezentuje jeden volebny okrsok
- **TerritorialUnit.hpp/cpp** – reprezentuje jednu uzemnu jednotku
- **Loader.hpp/cpp** – hlavna trieda na nacitavanie a spravu vsetkych udajov
- **DuplicateIgnoringHashTable.hpp** – hash tabulka ignorujuca duplicity
- **Algorithm.hpp** – univerzalny algoritmus `process` na spracovanie dat
- **HierarchyNavigator.hpp** – navigator pre pohyb po hierarchii
- **PreOrderIterator.hpp** – pre-order iterator hierarchie
- **sorts.hpp** – triediaci algoritmus HeapSort
- **main.cpp** – pouzivatelske rozhranie a hlavna funkcionalita
\pagebreak

# Použité údajové štruktúry
## Prebrate udajove struktury
Implementacia nasledujucich udajovych struktur je prebrata z cviceni:
- MultiWayExplicitHierarchy (libds) – hierarchia uzemnych jednotiek
- HashTable (libds) – zaklad pre DuplicateIgnoringHashTable
- ImplicitSequence (libds) – sekvencna struktura pre triedenie a filtrovanie
- Sort / HeapSort (libds) – triediaci algoritmus

## std::vector
Pouzity na ukladanie primarnych dat (obce, nazvy stran) a v entitach (District, 
TerritorialUnit). Vektor poskytuje kontinualnu pamat, rychly pristup cez index O(1) 
a efektivnu alokaciu pri nacitavani.

## MultiWayExplicitHierarchy
Hierarchia je implementovana ako viaccestny explicitny strom. Kazdy vrchol obsahuje 
odkaz na rodica a pole synov. Vhodna pre reprezentaciu uzemnych jednotiek, kde kazda 
jednotka moze mat viacero podriadenych. Pristup k synovi je O(1), prechod hierarchiou O(n).

## HashTable (DuplicateIgnoringHashTable)
Pouzita pre rychle vyhladavanie podla nazvu. Hash tabulka poskytuje priemernu zlozitost 
O(1) pre vlozenie aj vyhladanie. Duplicity su osetrene – pri pokuse o vlozenie 
existujuceho kluca sa prvok ignoruje.

## ImplicitSequence
Pouzita v Level 2 a Level 4 na ukladanie vyfiltrovanych vysledkov. Poskytuje 
kontinualnu pamat a kompatibilitu s HeapSort.

## HeapSort
Triedenie s casovou zlozitostou O(n log n) v najhorsom pripade. Stabilny, triedi 
priamo v ImplicitSequence bez potreby dodatocnej pamate.

\pagebreak

# Ďalšie požiadavky

## Úroveň 1

### UML diagram aktivit univerzalneho algoritmu

![UML diagram aktivit](img/UML-diagramAktivitAlg.png "Diagram aktivit algoritmu process"){ width=70% }

Algoritmus `process` prechadza sekvenciu od `first` po `last`. Pre kazdy prvok 
sa najprv vyhodnoti predikat. Ak predikat vrati `true`, zavola sa procesor, ktory 
prvok spracuje (napr. vlozi do vystupnej struktury alebo vypise). Nasledne sa 
iterator posunie na dalsi prvok. Algoritmus konci, ked iterator dosiahne `last`.

## Uroven 2

### Vizualizacia hierarchickej struktury

![Hierarchia uzemnych jednotiek](img/hierarchia.png "Ukazka hierarchie uzemnych jednotiek"){ width=80% }

Hierarchia sa sklada zo styroch urovni: Ceska republika (koren) → Kraje → Okresy → 
Obce. Kazda obec je listom stromu a obsahuje odkaz na povodne nacitane data 
pomocou `townPtr`.

### Sposob nacitavania udajov a zlozitost
Nacitavanie dat prebieha v styroch krokoch. Kazdy subor sa otvara a spracuva
prave raz. Kazdy riadok suboru sa cita maximalne raz.

1. **loadFirstData** – nacitanie obci z pscoco.csv. Pre kazdy riadok sa vytvori
   nova obec a vlozi sa do vektora `towns`. Vkladanie na koniec vektora je O(1)
   amortizovane. Celkova zlozitost O(n).

2. **loadParties** – nacitanie nazvov politickych stran zo strany.csv. Pre kazdy
   riadok sa ulozi nazov strany do vektora `partyNames` na index zodpovedajuci
   cislu strany. Vkladanie O(1), celkova zlozitost O(p), kde p je pocet stran.

3. **loadResults** – nacitanie volebnych vysledkov z pst4p.csv. Pre kazdy riadok
   sa najde prislusna obec v hash tabulke (O(1) priemerne) a okrsok v obci 
   (O(d), kde d je pocet okrskov obce, typicky male cislo). Hlasy sa pricitaju 
   priamo do vektora vysledkov okrsku. Vkladanie noveho okrsku je O(1) 
   amortizovane. Celkova zlozitost O(r), kde r je pocet zaznamov.

4. **loadHierarchy** – vytvorenie hierarchie z cnumnuts.csv. Pre kazdy riadok sa
   vytvori vrchol kraja alebo okresu vlozenim na koniec zoznamu synov rodica
   (O(1)). Nasledne sa pre kazdu obec vlozi vrchol obce do prislusneho okresu
   (O(1)). Celkova zlozitost O(h + n), kde h je pocet riadkov cnumnuts
   a n je pocet obci.

**Celkova zlozitost nacitavania: O(n + p + r + h), teda O(N), kde N je celkovy
pocet spracovanych riadkov vsetkych suborov.** Kazdy riadok sa spracuva prave raz
a vkladanie do struktur je O(1).

### Upravy vstupnych suborov

Subor `cnumnuts.csv` bol upraveny. Riadok `1100;"CZ0100";"Praha";109;"CZ0100"` 
bol zmeneny z povodneho `1199;"CZ0100";...` na `1100`, co zodpoveda 
spravnemu cislovaniu okresov v hlavnom meste Praha. Uprava zabezpecuje 
korektne priradenie obci do okresu Praha.

### Uprava PreOrderIterator

Iterator bol upraveny tak, aby sa po prejdeni celej podhierarchie spravne 
zastavil a nevracal sa na korenovy vrchol. Pridane boli:

- **root** – ukazovatel na startovaci vrchol (koren podhierarchie)
- **finished** – priznak, ci iterator uz presiel celu podhierarchiu

Pri prechode hierarchiou sa kontroluje, ci sme sa nevratili na uroveň 
korena (`root`). Ak ano a koren nema dalsieho surodenca, iterator nastavi 
`finished = true` a dalsie volanie `operator++` vrati `nullptr`, cim sa 
prehladavanie ukonci.

Tato uprava zabezpecuje, ze `process(startIt, endIt, ...)` spracuje 
korektne iba vrcholy v danej podhierarchii bez zacyklenia.

## Úroveň 3

### Analyza casovej zlozitosti operacii vloz a najdi v hash tabulke

Hash tabulka `DuplicateIgnoringHashTable` dedi od `ds::adt::HashTable` a pouziva
hashovaciu funkciu `std::hash<K>`. Kolizie su riesene zretazenim prvkov v
jednotlivych bucketoch.

**Operacia vloz (insert):**

1. Vypocet hashu kluca – O(1).
2. Overenie, ci kluc uz existuje, pomocou `tryFind` – O(1) priemerne.
3. Ak kluc neexistuje, vlozenie do prislusneho bucketu – O(1) priemerne.

V najhorsom pripade (vela kolizii) moze byt zlozitost O(m), kde m je pocet
prvkov v danom buckete. V praxi je vsak pocet kolizii minimalny.

**Operacia najdi (find):**

1. Vypocet hashu kluca – O(1).
2. Prehladanie bucketu – O(1) priemerne, O(m) v najhorsom pripade.

Priemerna zlozitost oboch operacii je O(1). Hash tabulka je preto vhodna na
rychle vyhladavanie uzemnych jednotiek podla nazvu.

### Prakticka analyza zlozitosti

Analyza bola vykonana pomocou nastroja `ComplexityAnalyzer` z cviceni.
Testovali sa operacie `insert` a `find` na hash tabulke s velkostami
od 1 000 po 10 000 prvkov.

**Vysledky pre insert:**

![Graf insert](img/ht-insert.png "Graf casovej zlozitosti operacie insert"){ width=10% }

Z nameranych dat je vidiet, ze cas operacie `insert` rastie velmi pomaly.
Pri 10-nasobnom zvacseni tabulky (z 1 000 na 10 000 prvkov) stupol cas
len priblizne 4-nasobne, co je blizko konstantnej zlozitosti O(1).

**Vysledky pre find:**

![Graf find](img/ht-find.png "Graf casovej zlozitosti operacie find"){ width=10% }

Podobne ako pri `insert`, aj operacia `find` vykazuje takmer konstantny cas
bez ohladu na velkost tabulky.

**Zaver:** Obe operacie maju v praxi priemernu zlozitost **O(1)**.

## Úroveň 4

### Triediaci algoritmus HeapSort

Pre triedenie je pouzita trieda `HeapSort`, ktora implementuje triedenie 
hromadou (heap sort). Algoritmus je implementovany v samostatnom subore 
`sorts.hpp` a je nezavisly od ostatnych casti projektu.

**Zlozitost:** O(n log n) v priemernom aj najhorsom pripade.

**Pamätova zlozitost:** O(1) dodatocnej pamate (triedenie na mieste).

**Vlastnosti algoritmu:**
- Algoritmus pracuje so strukturou `ImplicitSequence<TerritorialUnit>`.
- Komparator sa zadava ako lambda funkcia – `std::function<bool(const T&, const T&)>`.
- Bez upravy kodu algoritmu je mozne zmenit komparator.

**Pouzite komparatory:**

1. **compareAlphabetical** – triedenie podla nazvu uzemnej jednotky. 
   Porovnava nazvy retazcov (bez rozlisovania diakritiky).

2. **comparePartyResult** – triedenie podla poctu hlasov vybranej politickej 
   strany. Vysledky su zoradene zostupne (od najvyssieho poctu hlasov).

**Vypis utriedenej struktury:**
Na vypis sa pouziva algoritmus `process` z prvej urovne s predikatom 
`predTrue` a procesorom, ktory vypisuje nazov jednotky spolu s poctom 
hlasov (pri triedeni podla strany).

\pagebreak

# Používateľská príručka

## Spustenie aplikacie

1. Otvorte terminál v priecinku `build/semestral_project`.
2. Spustite aplikáciu príkazom `./semestral_project.exe`.

## Hlavne menu

Po spustení sa zobrazí hlavné menu s možnosťami:

- **1. Úroveň 1 (práca s obcami)** – filtrovanie obcí
- **2. Úroveň 2 (hierarchia)** – prehliadanie hierarchie územných jednotiek
- **3. Úroveň 3 (vyhľadávanie)** – vyhľadávanie jednotiek podľa názvu
- **4. Úroveň 4 (triedenie)** – triedenie vyfiltrovanej podhierarchie
- **5. Ukončiť** – ukončenie aplikácie

## Úroveň 1 – Filtrovanie obcí

1. Zvoľte možnosť **1** v hlavnom menu.
2. Vyberte typ filtra:
   - **1** – filtrovanie podľa začiatku názvu obce
   - **2** – filtrovanie podľa minimálneho počtu hlasov strany
   - **3** – výpis všetkých obcí
3. Zadajte požadované parametre (prefix názvu alebo číslo strany a minimálny
   počet hlasov).
4. Aplikácia vypíše vyfiltrované obce.

## Úroveň 2 – Hierarchia

1. Zvoľte možnosť **2** v hlavnom menu.
2. Zobrazí sa aktuálny uzol hierarchie.
3. Na navigáciu použite:
   - **P** – presun na rodičovský uzol
   - **C** – zobrazenie synov a presun na vybraného syna
   - **F** – filtrovanie podhierarchie (rovnaké možnosti ako v úrovni 1, plus
     filtrovanie podľa typu jednotky)
   - **B** – návrat do hlavného menu

## Úroveň 3 – Vyhľadávanie

1. Zvoľte možnosť **3** v hlavnom menu.
2. Zadajte typ jednotky (`kraj`, `okres`, alebo `obec`).
3. Zadajte názov jednotky.
4. Aplikácia vypíše nájdenú jednotku alebo oznámi, že jednotka nebola nájdená.

## Úroveň 4 – Triedenie

1. Zvoľte možnosť **4** v hlavnom menu.
2. Navigujte sa na požadovaný vrchol hierarchie (rovnako ako v úrovni 2).
   Potvrďte stlačením **S**.
3. Vyberte filter (rovnako ako v úrovni 1).
4. Vyberte komparátor:
   - **1** – abecedné triedenie podľa názvu
   - **2** – triedenie podľa počtu hlasov vybranej strany
5. Aplikácia vypíše utriedenú postupnosť.

\pagebreak

# Programátorská príručka

## Ako pridať nový predikát

Predikát je lambda funkcia, ktorá vracia `bool`. Pridanie nového predikátu
vyžaduje úpravu iba v používateľskom rozhraní (v príslušnej `runLevel*`
funkcii). Samotný algoritmus `process` sa nemení.

Príklad pridania predikátu na filtrovanie podľa kódu obce:

```cpp
// V runLevel1() alebo filterSubhierarchy() pridat do menu:
else if (choice == X) {
    size_t minCode, maxCode;
    std::cout << "Zadajte minimalny kod obce: ";
    std::cin >> minCode;
    std::cout << "Zadajte maximalny kod obce: ";
    std::cin >> maxCode;
    auto pred = [minCode, maxCode](const TerritorialUnit& t) {
        return t.getTownCode() >= minCode && t.getTownCode() <= maxCode;
    };
    process(loader.getTowns().begin(), loader.getTowns().end(),
            pred,
            [&filtered](const TerritorialUnit& t) { filtered.push_back(t); });
}
```
## Ako pridať nový komparátor

Komparátor je lambda funkcia typu std::function<bool(const T&, const T&)>.
Pridanie nového komparátora vyžaduje úpravu iba v runLevel4().

Príklad pridania komparátora podľa kódu obce:

```cpp
// V runLevel4() pridat do menu:
else if (c == X) {
    comp = [](const TerritorialUnit& a, const TerritorialUnit& b) {
        return a.getTownCode() < b.getTownCode();
    };
}
```

## Ako pridať nový procesor
Procesor je lambda funkcia, ktorá spracuje prvok. Môže ho napríklad vypísať
alebo vložiť do inej štruktúry.

Príklad procesora, ktorý počíta celkový súčet hlasov:
```cpp
size_t totalVotes = 0;
auto procSum = [&totalVotes](const TerritorialUnit& u) {
    const auto& cum = u.getCumulativeResults();
    for (size_t i = 1; i < cum.size(); i++) {
        totalVotes += cum[i];
    }
};
auto predTrue = [](const TerritorialUnit&) { return true; };
process(data.begin(), data.end(), predTrue, procSum);
std::cout << "Celkovy pocet hlasov: " << totalVotes << std::endl;
```

