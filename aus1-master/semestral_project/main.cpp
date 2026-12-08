#include <iostream>
#include <Windows.h>
#include "PreOrderIterator.hpp"
#include "Loader.hpp"
#include "Algorithm.hpp"
#include "HierarchyNavigator.hpp"
#include <cctype>
#include <functional>
#include <libds/amt/implicit_sequence.hpp>
#include <libds/adt/sorts.hpp>
#include <heap/heap-monitor.hpp>

// --- Pomocne funkcie ---

/** @brief Vrati nazov uzemnej jednotky. */
std::string getUnitName(const TerritorialUnit& unit) {
    return unit.getName();
}

/** @brief Prevedie typ uzemnej jednotky na string. */
std::string typeToString(TerritorialUnit::Type t) {
    switch(t) {
        case TerritorialUnit::COUNTRY: return "ČR";
        case TerritorialUnit::REGION: return "kraj";
        case TerritorialUnit::DISTRICT: return "okres";
        case TerritorialUnit::TOWN: return "obec";
        default: return "neznámy";
    }
}

/** @brief Vypise zoznam vsetkych politickych stran. */
void printParties(const Loader& loader) {
    std::cout << "\nZoznam politických strán (číslo: názov):\n";
    for (size_t i = 1; i <= loader.getPartyCount(); ++i) {
        std::cout << i << ". " << loader.getPartyNames()[i] << std::endl;
    }
}

/**
 * @brief Procesor na vypis TU.
 * 
 * Pri obciach vypisuje kod, okres, kraj, pocet okrskov a priklad vysledkov.
 * Pri vyssich celkoch vypisuje celkovy pocet hlasov.
 */
auto procPrint = [](const TerritorialUnit& unit) {
    std::cout << typeToString(unit.getType()) << ": " << unit.getName();
    
    if (unit.getType() == TerritorialUnit::TOWN) {
        std::cout << " (kód: " << unit.getTownCode()
                  << ", okres: " << unit.getCountyCode()
                  << ", kraj: " << unit.getRegionCode()
                  << ", počet okrskov: " << unit.getDistricts().size() << ")";
        
        if (!unit.getDistricts().empty()) {
            const auto& firstDistrict = unit.getDistricts().front();
            const auto& results = firstDistrict.getResults();
            std::cout << "\n  Príklad výsledkov v prvom okrsku (strana: hlasy): ";
            bool any = false;
            for (size_t i = 1; i < results.size(); ++i) {
                if (results[i] > 0) {
                    if (any) std::cout << ", ";
                    std::cout << i << ":" << results[i];
                    any = true;
                }
            }
            if (!any) std::cout << "žiadne hlasy";
        }
    } else {    //country, region, district kumulativne vysledky
        const auto& cumResults = unit.getCumulativeResults();
        if (!cumResults.empty()) {
            size_t total = 0;
            for (size_t i = 1; i < cumResults.size(); i++) {
                total += cumResults[i];
            }
            if (total > 0) {
                std::cout << " (celkovo hlasov: " << total << ")";
            }
        }
    }
    std::cout << std::endl;
};

//-------------------------------------------------------------------
// LEVEL 1 - Filtrovanie obci
//-------------------------------------------------------------------

void runLevel1(Loader& loader) {
    while (true) {
        std::cout << "\n============ LEVEL 1 - PRÁCA S OBCAMI ============\n";
        std::cout << "1. Filtrovat obce podla zaciatku nazvu\n";
        std::cout << "2. Filtrovat obce podla minimalneho poctu hlasov strany vo vsetkych okrskoch\n";
        std::cout << "3. Vypisat vsetky obce\n";
        std::cout << "4. Späť do hlavného menu\n";
        std::cout << "Vyberte: ";
        int choice;
        std::cin >> choice;

        if (choice == 4) break;

        std::vector<TerritorialUnit> filtered;

        if (choice == 1) {
            // Predikat: nazov obce zacina na zadany retazec
            std::string prefix;
            std::cout << "Zadajte zaciatocny retazec: ";
            std::cin >> prefix;
            auto pred = [&prefix](const TerritorialUnit& t) {
                return t.getName().find(prefix) == 0;
            };
            process(loader.getTowns().begin(), loader.getTowns().end(),
                    pred,
                    [&filtered](const TerritorialUnit& t) { filtered.push_back(t); });
        }
        else if (choice == 2) {
            // Predikat: strana ma aspon X hlasov v kazdom okrsku obce
            printParties(loader);
            size_t partyIndex, minVotes;
            std::cout << "Cislo strany: ";
            std::cin >> partyIndex;
            if (partyIndex < 1 || partyIndex > loader.getPartyCount()) {
                std::cout << "Neplatne cislo.\n";
                continue;
            }
            std::cout << "Minimalny pocet hlasov v kazdom okrsku: ";
            std::cin >> minVotes;
            auto pred = [partyIndex, minVotes](const TerritorialUnit& t) {
                const auto& districts = t.getDistricts();
                if (districts.empty()) return false;
                for (const auto& d : districts) {
                    const auto& r = d.getResults();
                    if (partyIndex >= r.size() || r[partyIndex] < minVotes) return false;
                }
                return true;
            };
            process(loader.getTowns().begin(), loader.getTowns().end(),
                    pred,
                    [&filtered](const TerritorialUnit& t) { filtered.push_back(t); });
        }
        else if (choice == 3) {
            // Predikat predTrue: vzdy vrati true (vypis vsetkych)
            auto predTrue = [](const TerritorialUnit&) { return true; };
            process(loader.getTowns().begin(), loader.getTowns().end(),
                    predTrue,
                    [&filtered](const TerritorialUnit& t) { filtered.push_back(t); });
        }
        else {
            std::cout << "Neplatna volba.\n";
            continue;
        }

        // Vypis vyfiltrovanych vysledkov pomocou algoritmu process
        auto predTrue = [](const TerritorialUnit&) { return true; };
        process(filtered.begin(), filtered.end(), predTrue, procPrint);
        std::cout << "\nVyfiltrovanych obci: " << filtered.size() << std::endl;
    }
}

//-------------------------------------------------------------------
// LEVEL 2 - Hierarchia
//-------------------------------------------------------------------

/**
 * @brief Filtrovanie podhierarchie z aktualneho vrcholu.
 * 
 * Pouziva algoritmus process s PreOrderIteratorom.
 * Vysledok uklada do ImplicitSequence.
 */
void filterSubhierarchy(Loader& loader, HierarchyNavigator& nav) {
    std::cout << "\n--- FILTROVANIE PODHIERARCHIE ---\n";
    std::cout << "1. Názov začína na reťazec\n";
    std::cout << "2. Strana získala aspoň X hlasov\n";
    std::cout << "3. Všetky uzly\n";
    std::cout << "4. Typ jednotky (kraj/okres/obec)\n";
    std::cout << "Voľba: ";
    int predChoice;
    std::cin >> predChoice;

    std::function<bool(const TerritorialUnit&)> predicate;

    if (predChoice == 1) {
        std::string prefix;
        std::cout << "Zadajte prefix: ";
        std::cin >> prefix;
        predicate = [prefix](const TerritorialUnit& unit) {
            return unit.getName().find(prefix) == 0;
        };
    }
    else if (predChoice == 2) {
        printParties(loader);
        size_t partyIdx, minVotes;
        std::cout << "Číslo strany: ";
        std::cin >> partyIdx;
        if (partyIdx < 1 || partyIdx > loader.getPartyCount()) {
            std::cout << "Neplatné číslo.\n";
            return;
        }
        std::cout << "Minimálny počet hlasov: ";
        std::cin >> minVotes;
        predicate = [partyIdx, minVotes](const TerritorialUnit& unit) {
            if (unit.getType() == TerritorialUnit::TOWN && unit.getTownPtr()) {
                // Obec: kontrolujeme každý okrsok
                const auto& districts = unit.getTownPtr()->getDistricts();
                if (districts.empty()) return false;
                for (const auto& district : districts) {
                    const auto& res = district.getResults();
                    if (partyIdx >= res.size() || res[partyIdx] < minVotes)
                        return false;
                }
                return true;
            } else {
                // Vyššie celky - kumulatívne výsledky
                const auto& res = unit.getCumulativeResults();
                if (partyIdx >= res.size()) return false;
                return res[partyIdx] >= minVotes;
            }
        };
    }
    else if (predChoice == 3) {
        predicate = [](const TerritorialUnit&) { return true; };
    }
    else if (predChoice == 4) {
        std::string typ;
        std::cout << "Zadajte typ (kraj/okres/obec): ";
        std::cin >> typ;
        TerritorialUnit::Type req;
        if (typ == "kraj") req = TerritorialUnit::REGION;
        else if (typ == "okres") req = TerritorialUnit::DISTRICT;
        else if (typ == "obec") req = TerritorialUnit::TOWN;
        else {
            std::cout << "Neznámy typ.\n";
            return;
        }
        predicate = [req](const TerritorialUnit& unit) { 
            return unit.getType() == req; 
        };
    }
    else {
        std::cout << "Neplatná voľba.\n";
        return;
    }

    ds::amt::ImplicitSequence<TerritorialUnit> filtered;
    auto procInsert = [&filtered](const TerritorialUnit& unit) {
        filtered.emplaceLast().data = unit;
    };

    TerritorialHierarchy& hierarchy = loader.getHierarchy();
    PreOrderIterator startIt(&hierarchy, nav.getCurrentBlock());
    PreOrderIterator endIt(&hierarchy, nullptr);

    process(startIt, endIt, predicate, procInsert);

    // vypis
    auto predTrue = [](const TerritorialUnit&) { return true; };
    process(filtered.begin(), filtered.end(), predTrue, procPrint);
    std::cout << "\nVyfiltrovaných uzlov: " << filtered.size() << std::endl;
}

void runLevel2(Loader& loader) {
    auto& hierarchy = loader.getHierarchy();
    TerritorialBlock* root = hierarchy.accessRoot();
    if (root == nullptr) {
        std::cout << "Hierarchia nie je načítaná. Najprv načítajte cnumnuts.csv.\n";
        return;
    }

    HierarchyNavigator nav(&hierarchy, root);

    while (true) {
        const auto& data = nav.getData();
        std::cout << "\n=== AKTUÁLNY UZOL ===\n";
        std::cout << "Názov: " << data.getName() << " (" << typeToString(data.getType()) << ")\n";
        std::cout << "Počet podriadených: " << nav.getChildrenCount() << "\n";
        
        const auto& cumResults = data.getCumulativeResults();
        if (!cumResults.empty() && cumResults.size() > 1) {
            std::cout << "Kumulatívne hlasy: ";
            for (size_t i = 1; i < cumResults.size(); i++) {
                if (cumResults[i] > 0) {
                    std::cout << i << ":" << cumResults[i] << " ";
                }
            }
            std::cout << std::endl;
        }

        std::cout << "\nMožnosti:\n";
        std::cout << "  [P]arent" << (nav.canMoveUp() ? "" : " (nedostupné)") << "\n";
        std::cout << "  [C]hildren\n";
        std::cout << "  [F]ilter\n";
        std::cout << "  [B]ack\n";
        std::cout << "Voľba: ";
        char cmd;
        std::cin >> cmd;
        cmd = static_cast<char>(std::toupper(cmd));

        if (cmd == 'P') {
            if (nav.canMoveUp()) nav.moveToParent();
            else std::cout << "Už si v koreni.\n";
        }
        else if (cmd == 'C') {
            size_t cnt = nav.getChildrenCount();
            if (cnt == 0) {
                std::cout << "Žiadne podriadené jednotky.\n";
                continue;
            }
            for (size_t i = 0; i < cnt; ++i)
                std::cout << "  " << i << ". " << nav.getChildName(i) 
                         << " (" << typeToString(nav.getChildType(i)) << ")\n";
            std::cout << "Zadajte číslo: ";
            size_t idx;
            std::cin >> idx;
            if (nav.canMoveToChild(idx)) nav.moveToChild(idx);
            else std::cout << "Neplatný index.\n";
        }
        else if (cmd == 'F') {
            filterSubhierarchy(loader, nav);
        }
        else if (cmd == 'B') {
            break;
        }
        else {
            std::cout << "Neplatná voľba.\n";
        }
    }
}

//-------------------------------------------------------------------
// LEVEL 3 - Vyhladavanie - vyhladavanie uzemnych jednotiek podla nazvu.
//-------------------------------------------------------------------

void runLevel3(Loader& loader) {
    std::cout << "\n=== LEVEL 3 - VYHĽADÁVANIE ===\n";
    std::cout << "Zadajte typ (kraj/okres/obec): ";
    std::string typeStr;
    std::cin >> typeStr;
    
    std::cout << "Zadajte názov: ";
    std::string name;
    std::cin.ignore();
    std::getline(std::cin, name);
    
    TerritorialUnit* found = nullptr;
    bool success = false;
    
    // Vyhladanie v spravnej tabulke podla typu
    if (typeStr == "kraj") {
        success = loader.findRegion(name, found);
    } else if (typeStr == "okres") {
        success = loader.findDistrict(name, found);
    } else if (typeStr == "obec") {
        success = loader.findTown(name, found);
    } else {
        std::cout << "Neplatný typ.\n";
        return;
    }
    
    if (success && found) {
        procPrint(*found);
    } else {
        std::cout << "Územná jednotka '" << name << "' nenájdená.\n";
    }
}

// ===================================================================
// LEVEL 4 - Triedenie
// ===================================================================

/**
 * @brief Spusti uroven 4 - triedenie vyfiltrovanej podhierarchie.
 * 
 * Postup:
 * 1. Navigacia na vrchol hierarchie (rovnako ako v Level 2).
 * 2. Filtrovanie podhierarchie pomocou algoritmu process (z Level 1).
 *    Vysledok sa uklada do ImplicitSequence.
 * 3. Volba komparatora:
 *    - compareAlphabetical: triedenie podla nazvu
 *    - comparePartyResult: triedenie podla poctu hlasov vybranej strany
 * 4. Spustenie HeapSort (O(n log n)) nad ImplicitSequence.
 * 5. Vypis utriedenej postupnosti aj s hodnotami, podla ktorych sa triedilo.
 */
void runLevel4(Loader& loader) {
    auto& hierarchy = loader.getHierarchy();
    TerritorialBlock* root = hierarchy.accessRoot();
    HierarchyNavigator nav(&hierarchy, root);

    std::cout << "\n=== ÚROVEŇ 4 - TRIEDENIE ===\n";

    // --- 1. Navigacia ---
    std::cout << "Navigujte sa na požadovaný vrchol.\n";
    while (true) {
        std::cout << "DEBUG: Filtrujem od: " << nav.getData().getName() 
          << " (" << typeToString(nav.getData().getType()) << ")\n";
        std::cout << "[P]arent, [C]hildren, [S]em tu: ";
        char cmd;
        std::cin >> cmd;
        cmd = std::toupper(cmd);
        if (cmd == 'S') break;
        if (cmd == 'P') {
            if (nav.canMoveUp()) nav.moveToParent();
        } else if (cmd == 'C') {
            size_t cnt = nav.getChildrenCount();
            for (size_t i = 0; i < cnt; ++i)
                std::cout << i << ". " << nav.getChildName(i) << "\n";
            std::cout << "Index: ";
            size_t idx;
            std::cin >> idx;
            if (idx < cnt) nav.moveToChild(idx);
        }
    }

    // --- 2. Filter (algoritmus z 1.level) ---
    std::cout << "\nFilter:\n1. Prefix názvu\n2. Min. hlasy strany\n3. Všetky\nVoľba: ";
    int f;
    std::cin >> f;

    std::function<bool(const TerritorialUnit&)> pred;
    if (f == 1) {
        std::string p;
        std::cout << "Prefix: ";
        std::cin >> p;
        pred = [p](const TerritorialUnit& u) { return u.getName().find(p) == 0; };
    } else if (f == 2) {
        printParties(loader);
        size_t pi, mv;
        std::cout << "Strana: ";
        std::cin >> pi;
        std::cout << "Min. hlasy: ";
        std::cin >> mv;
        pred = [pi, mv](const TerritorialUnit& u) {
            if (u.getType() == TerritorialUnit::TOWN && u.getTownPtr()) {
                for (const auto& d : u.getTownPtr()->getDistricts())
                    if (pi < d.getResults().size() && d.getResults()[pi] >= mv) return true;
                return false;
            }
            return pi < u.getCumulativeResults().size() && u.getCumulativeResults()[pi] >= mv;
        };
    } else {
        pred = [](const TerritorialUnit&) { return true; };
    }

    ds::amt::ImplicitSequence<TerritorialUnit> filtered;
    auto procInsert = [&filtered](const TerritorialUnit& u) {
        filtered.emplaceLast().data = u;
    };

    // Ak sme v listovom vrchole (obec bez synov), filtrujeme len tento vrchol
    if (nav.getChildrenCount() == 0) {
        if (pred(nav.getData())) {
            filtered.emplaceLast().data = nav.getData();
        }
    } else {
        PreOrderIterator it(&hierarchy, nav.getCurrentBlock());
        PreOrderIterator end(&hierarchy, nullptr);
        process(it, end, pred, procInsert);
    }

    std::cout << "Vyfiltrovaných: " << filtered.size() << "\n";
    if (filtered.size() == 0) return;

    // --- 3. Komparator ---
    std::cout << "\nKomparátor:\n1. Abecedne\n2. Podľa strany\nVoľba: ";
    int c;
    std::cin >> c;

    std::function<bool(const TerritorialUnit&, const TerritorialUnit&)> comp;
    size_t vybranaStrana = 0;

    if (c == 1) {
        comp = [](const TerritorialUnit& a, const TerritorialUnit& b) {
            return a.getName() < b.getName();
        };
    } else {
        printParties(loader);
        std::cout << "Strana: ";
        std::cin >> vybranaStrana;
        comp = [vybranaStrana](const TerritorialUnit& a, const TerritorialUnit& b) {
            auto getHlasy = [vybranaStrana](const TerritorialUnit& u) -> size_t {
                if (u.getType() == TerritorialUnit::TOWN && u.getTownPtr()) {
                    size_t sum = 0;
                    for (const auto& d : u.getTownPtr()->getDistricts())
                        if (vybranaStrana < d.getResults().size()) sum += d.getResults()[vybranaStrana];
                    return sum;
                }
                if (vybranaStrana < u.getCumulativeResults().size())
                    return u.getCumulativeResults()[vybranaStrana];
                return 0;
            };
            return getHlasy(a) > getHlasy(b);  // zostupne
        };
    }

    // --- 4. Triedenie (HeapSort, O(n log n)) ---
    ds::adt::HeapSort<TerritorialUnit> sorter;
    sorter.sort(filtered, comp);

    // --- 5. Vypis ---
    std::cout << "\n=== UTRIEDENÉ ===\n";
    auto printProc = [c, vybranaStrana](const TerritorialUnit& u) {
        std::cout << typeToString(u.getType()) << ": " << u.getName();
        if (c == 2) {
            size_t hlasy = 0;
            if (u.getType() == TerritorialUnit::TOWN && u.getTownPtr()) {
                for (const auto& d : u.getTownPtr()->getDistricts())
                    if (vybranaStrana < d.getResults().size()) hlasy += d.getResults()[vybranaStrana];
            } else if (vybranaStrana < u.getCumulativeResults().size()) {
                hlasy = u.getCumulativeResults()[vybranaStrana];
            }
            std::cout << " - hlasy: " << hlasy;
        }
        std::cout << std::endl;
    };

    auto predTrue = [](const TerritorialUnit&) { return true; };
    process(filtered.begin(), filtered.end(), predTrue, printProc);
}

// ===================================================================
// MAIN
// ===================================================================

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    std::cout << "Spúšťam program..." << std::endl;

    Loader loader;
    loader.loadFirstData("../../semestral_project/data/pscoco.csv");
    loader.loadParties("../../semestral_project/data/strany.csv");
    loader.loadResults("../../semestral_project/data/pst4p.csv");
    loader.loadHierarchy("../../semestral_project/data/cnumnuts.csv");

    std::cout << "Načítanie dokončené. Počet obcí: " << loader.getTowns().size() << std::endl;

    while (true) {
    std::cout << "\n=== HLAVNÉ MENU ===\n";
    std::cout << "1. Úroveň 1 (práca s obcami)\n";
    std::cout << "2. Úroveň 2 (hierarchia)\n";
    std::cout << "3. Úroveň 3 (vyhľadávanie)\n";
    std::cout << "4. Úroveň 4 (triedenie)\n";  
    std::cout << "5. Ukončiť\n";                
    std::cout << "Vyberte: ";
    int choice;
    std::cin >> choice;

    if (choice == 5) break;                     
    if (choice == 1) runLevel1(loader);
    else if (choice == 2) runLevel2(loader);
    else if (choice == 3) runLevel3(loader);
    else if (choice == 4) runLevel4(loader);    
    else std::cout << "Neplatná voľba.\n";
}

    return 0;
}