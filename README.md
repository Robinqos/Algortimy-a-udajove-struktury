# Algoritmy a údajové štruktúry 1 (AUS1)

**Autor:** Róbert Cedzo  
**Škola:** Fakulta riadenia a informatiky, Žilinská univerzita v Žiline

Repozitár obsahuje vypracovanie semestrálnej práce a cvičení z predmetu **Algoritmy a údajové štruktúry 1** v jazyku C++.

## Štruktúra repozitára
* `aus1-master/` – zdrojové kódy projektu (implementácia údajových štruktúr, triedenie, filtrovanie a aplikačná vrstva)
* `README.md` – dokumentácia a návod na spustenie projektu

## Použité technológie a knižnice
* **Jazyk:** C++ (C++17 / C++20)
* **Build systém:** CMake / Visual Studio 2022
* **Knižnice:** Štandardná knižnica C++ (STL) a školská knižnica údajových štruktúr `libds` (amt, adt)

## Funkcionalita semestrálnej práce
* Načítanie a spracovanie vstupných dát zo súborov (CSV)
* Hierarchická reprezentácia dát (napr. územné jednotky / obce / okresy / kraje)
* Filtrovanie záznamov podľa zadaných predikátov (napr. názov, typ, počet obyvateľov, výmera)
* Triedenie výsledkov pomocou vlastných komparátorov
* Využitie tabuľkových štruktúr (napr. `HashTable` / `Treap` / `SortedSequenceTable`) na rýchle vyhľadávanie podľa kľúča

## Požiadavky a spustenie

### Možnosť 1: Visual Studio 2022 (Windows)
1. Naklonujte repozitár do počítača:
   ```bash
   git clone https://github.com
   ```
2. Otvorte priečinok `aus1-master` vo **Visual Studio 2022** (*Open a local folder* pre CMake projekt alebo otvorte `.sln` súbor).
3. Zvoľte konfiguráciu **Release** alebo **Debug** a spustite projekt klávesou **F5** (alebo **Ctrl + F5**).

### Možnosť 2: CMake (Príkazový riadok)
```bash
cd aus1-master
mkdir build && cd build
cmake ..
cmake --build .
```

## Vstupné dáta
Ak aplikácia vyžaduje vstupné `.csv` súbory, uistite sa, že sú umiestnené v pracovnom adresári aplikácie (alebo zadajte správnu relatívnu cestu v konzolovom menu po spustení).
