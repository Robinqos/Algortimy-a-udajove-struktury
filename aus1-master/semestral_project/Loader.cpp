#include <fstream>
#include <sstream>
#include "Loader.hpp"
#include <iostream>
#include <algorithm>


//void Loader::loadFirstData(std::string fileName) {
    //std::ifstream file = OpenFile(fileName);

    //std::string line;
    //while(std::getline(file, line)) {
        //do string streamu
    //    std::stringstream readedLine(line);
        //precitat do premennych
        //podla bodkociariek rozdelit do prem
    //    std::string name;
    //    std::getline(readedLine, name, ';');

        //vytvorit dedinu
    //    TerritorialUnit* town = new TerritorialUnit();
        
    //} 
//}
void Loader::loadFirstData(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Chyba: nepodarilo sa otvoriť " << fileName << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line);

    towns.reserve(6400);    //alokujem pamat, nerobi potom alokaciu

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;

        // KRAJ (0)
        std::getline(ss, token, ';');
        size_t kraj = std::stoul(token);
        // OKRES (1)
        std::getline(ss, token, ';');
        size_t okres = std::stoul(token);
        // skip CPOU, ORP
        std::getline(ss, token, ';');
        std::getline(ss, token, ';');
        // OBEC (4)
        std::getline(ss, token, ';');
        size_t obecKod = std::stoul(token);
        // NAZEVOBCE (5)
        std::getline(ss, token, ';');
        std::string nazev = token;

        // prec uvodzovky
        if (nazev.size() >= 2 && nazev.front() == '"' && nazev.back() == '"') {
            nazev = nazev.substr(1, nazev.size() - 2);
        }

        towns.emplace_back(nazev, obecKod, okres, kraj);
    }

    std::cout << "Načítaných obcí: " << towns.size() << std::endl;
}


void Loader::loadParties(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Chyba: nepodarilo sa otvoriť " << fileName << std::endl;
        return;
    }

    std::string line;
    size_t maxNum = 0;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::getline(ss, token, ';');
        size_t cislo = std::stoul(token);
        std::getline(ss, token, ';');
        std::string name = token;
        // uvodzovky
        if (name.size() >= 2 && name.front() == '"' && name.back() == '"') {
            name = name.substr(1, name.size() - 2);
        }
        if (cislo > maxNum) maxNum = cislo;
        if (partyNames.size() <= cislo) partyNames.resize(cislo + 1);
        partyNames[cislo] = name;
    }
    partyCount = maxNum;
    std::cout << "Načítaných strán: " << partyCount << std::endl;
}

void Loader::loadResults(const std::string& fileName) {
    // 1. Vytvorime hash tabulku pre rychle najdenie obce podla kodu – O(1)
    DuplicateIgnoringHashTable<size_t, TerritorialUnit*> townByCode;
    for (auto& town : towns) {
        townByCode.insert(town.getTownCode(), &town);
    }

    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Chyba: nepodarilo sa otvoriť " << fileName << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line);           // preskocime hlavicku

    size_t okrskov = 0;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;

        for (int i = 0; i < 5; ++i) std::getline(ss, token, ';');
        
        std::getline(ss, token, ';');
        size_t obecKod = std::stoul(token);
        std::getline(ss, token, ';');
        size_t okrsekCislo = std::stoul(token);
        std::getline(ss, token, ';');   // skip
        std::getline(ss, token, ';');
        size_t stranaCislo = std::stoul(token);
        std::getline(ss, token, ';');
        size_t pocHlasu = std::stoul(token);

        if (stranaCislo < 1 || stranaCislo > partyCount) continue;

        // Najdeme obec v hash tabulke – O(1)
        TerritorialUnit* town = nullptr;
        try {
            town = townByCode.find(obecKod);
        } catch (const std::out_of_range&) {
            continue;   // obec neexistuje, preskocime
        }

        // Najdeme alebo vytvorime okrsok v obci
        District* targetDistrict = nullptr;
        for (auto& d : town->getDistricts()) {
            if (d.getDistrictNumber() == okrsekCislo) {
                targetDistrict = &d;
                break;
            }
        }

        if (targetDistrict == nullptr) {
            District newDistrict(town, okrsekCislo, partyCount);
            town->addDistrict(newDistrict);
            targetDistrict = &town->getDistricts()[town->getDistricts().size() - 1];
            ++okrskov;
        }

        // Pridame hlasy strane v okrsku
        size_t aktualneHlasy = targetDistrict->getResults()[stranaCislo];
        targetDistrict->setResult(stranaCislo, aktualneHlasy + pocHlasu);
    }

    std::cout << "Nacitanych okrskov: " << okrskov << std::endl;
}

void Loader::loadHierarchy(const std::string& cnumnutsFile) {
    std::ifstream file(cnumnutsFile);
    if (!file.is_open()) {
        std::cerr << "Chyba: nepodarilo sa otvoriť " << cnumnutsFile << std::endl;
        return;
    }

    hierarchy.emplaceRoot();
    TerritorialBlock* root = hierarchy.accessRoot();
    root->data = TerritorialUnit(TerritorialUnit::COUNTRY, "Česká republika");
    
    TerritorialBlock* regionMap[100] = {nullptr};
    TerritorialBlock* districtMap[10000] = {nullptr};
    
    std::string line;
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        char* cstr = new char[line.length() + 1];
        strcpy(cstr, line.c_str());
        
        char* token = strtok(cstr, ";");
        if (!token) { delete[] cstr; continue; }
        int numnuts = std::stoi(token);
        
        token = strtok(nullptr, ";");
        if (!token) { delete[] cstr; continue; }
        std::string nuts(token);
        if (nuts.size() >= 2 && nuts.front() == '"' && nuts.back() == '"') {
            nuts = nuts.substr(1, nuts.size() - 2);
        }
        
        token = strtok(nullptr, ";");
        if (!token) { delete[] cstr; continue; }
        std::string name(token);
        if (name.size() >= 2 && name.front() == '"' && name.back() == '"') {
            name = name.substr(1, name.size() - 2);
        }
        
        delete[] cstr;
        
        if (nuts == "CZ" || nuts == "CZZZZZ") continue;
        if (nuts.length() == 4) continue;
        
        // Kraj (CZ0XX)
        if (nuts.length() == 5) {
            int regionIdx = numnuts / 100;
            
            TerritorialBlock& region = hierarchy.emplaceSon(*root, hierarchy.degree(*root));
            region.data = TerritorialUnit(TerritorialUnit::REGION, name);
            regionMap[regionIdx] = &region;
            
            // 3.level
            regionsTable.insert(name, &region.data);
        }
        // Okres (CZ0XXX)
        else if (nuts.length() == 6) {
            int regionIdx = (numnuts / 100);
            
            if (regionMap[regionIdx] == nullptr) {
                continue;
            }
            
            TerritorialBlock& district = hierarchy.emplaceSon(*regionMap[regionIdx], 
                                                            hierarchy.degree(*regionMap[regionIdx]));
            district.data = TerritorialUnit(TerritorialUnit::DISTRICT, name);
            districtMap[numnuts] = &district;
            
            // 3.level
            districtsTable.insert(name, &district.data);
        }
    }
    
    file.close();
    
    // Zahraničie
    TerritorialBlock& foreignRegion = hierarchy.emplaceSon(*root, hierarchy.degree(*root));
    foreignRegion.data = TerritorialUnit(TerritorialUnit::REGION, "Zahraničí");
    regionsTable.insert("Zahraničí", &foreignRegion.data);  
    
    TerritorialBlock& foreignDistrict = hierarchy.emplaceSon(foreignRegion, hierarchy.degree(foreignRegion));
    foreignDistrict.data = TerritorialUnit(TerritorialUnit::DISTRICT, "Zahraničí");
    districtMap[9999] = &foreignDistrict;
    districtsTable.insert("Zahraničí", &foreignDistrict.data);  
    
    // Priradenie obcí
    size_t assigned = 0;
    size_t notAssigned = 0;
    
    for (auto& town : towns) {
        size_t countyCode = town.getCountyCode();
        
        if (countyCode >= 10000 || districtMap[countyCode] == nullptr) {
            notAssigned++;
            continue;
        }
        
        TerritorialBlock& townNode = hierarchy.emplaceSon(*districtMap[countyCode], 
                                                        hierarchy.degree(*districtMap[countyCode]));
        town.setTownPtr(&town);
        townNode.data = town;
        townNode.data.setTownPtr(&town);
        
        // 3.level
        townsTable.insert(town.getName(), &townNode.data);
        
        assigned++;
    }
    
    std::cout << "Priradenych obci: " << assigned << ", nepriradenych: " << notAssigned << std::endl;
    
    if (partyCount > 0) {
        initializeCumulativeResults(root);
    }
    
    std::cout << "Hierarchia načítaná." << std::endl;
}

void Loader::initializeCumulativeResults(TerritorialBlock* node) {
    if (!node) return;
    
    node->data.initCumulativeResults(partyCount);
    
    if (node->data.getType() == TerritorialUnit::TOWN && node->data.getTownPtr()) {
        for (const auto& district : node->data.getTownPtr()->getDistricts()) {
            const auto& res = district.getResults();
            for (size_t i = 1; i <= partyCount; i++) {
                node->data.getCumulativeResults()[i] += res[i];
            }
        }
    }
    
    for (size_t i = 0; i < hierarchy.degree(*node); i++) {
        TerritorialBlock* son = hierarchy.accessSon(*node, i);
        initializeCumulativeResults(son);
        
        if (node->data.getType() != TerritorialUnit::TOWN) {
            for (size_t j = 1; j <= partyCount; j++) {
                node->data.getCumulativeResults()[j] += son->data.getCumulativeResults()[j];
            }
        }
    }
}
// 3 level
bool Loader::findRegion(const std::string& name, TerritorialUnit*& out) {
    out = nullptr;
    try {
        out = regionsTable.find(name);
        return true;
    } catch (const std::out_of_range&) {
        return false;
    }
}

bool Loader::findDistrict(const std::string& name, TerritorialUnit*& out) {
    out = nullptr;
    try {
        out = districtsTable.find(name);
        return true;
    } catch (const std::out_of_range&) {
        return false;
    }
}

bool Loader::findTown(const std::string& name, TerritorialUnit*& out) {
    out = nullptr;
    try {
        out = townsTable.find(name);
        return true;
    } catch (const std::out_of_range&) {
        return false;
    }
}
