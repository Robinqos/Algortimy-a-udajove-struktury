#pragma once 
#include "TerritorialUnit.hpp"
#include "libds/amt/explicit_hierarchy.hpp"  
#include "DuplicatesIgnorHashTable.hpp"


using TerritorialBlock = ds::amt::MultiWayExplicitHierarchyBlock<TerritorialUnit>;
using TerritorialHierarchy = ds::amt::MultiWayExplicitHierarchy<TerritorialUnit>;

/**
 * @brief Hlavna trieda na nacitavanie a spravu vsetkych udajov.
 * 
 * Nacitava obce, politicke strany, volebne vysledky a vytvara
 * hierarchiu uzemnych jednotiek. Obsahuje hash tabulku pre
 * rychle vyhladavanie podla nazvu.
 */
class Loader {
private:
    //std::vector<TerritorialUnit*> towns;         rudo
    std::vector<TerritorialUnit> towns; 
    std::vector<std::string> partyNames;
    size_t partyCount = 0;

    TerritorialHierarchy hierarchy;

    void initializeCumulativeResults(TerritorialBlock* node);

    //3 level
    DuplicateIgnoringHashTable<std::string, TerritorialUnit*> regionsTable;
    DuplicateIgnoringHashTable<std::string, TerritorialUnit*> districtsTable;
    DuplicateIgnoringHashTable<std::string, TerritorialUnit*> townsTable;

public:
    Loader() = default;
    ~Loader() = default;

    //void loadFirstData(std::string fileName);
    void loadFirstData(const std::string& fileName);        //pscoco(obce)
    void loadParties(const std::string& fileName);          //strany
    void loadResults(const std::string& fileName);          //pst4p(volebne vysledky)

    void loadHierarchy(const std::string& cnumnutsFile);    //cnumnuts(uzemne jednotky)

    const std::vector<TerritorialUnit>& getTowns() const { return towns; }
    const std::vector<std::string>& getPartyNames() const { return partyNames; }
    size_t getPartyCount() const { return partyCount; }

    const TerritorialHierarchy& getHierarchy() const { return hierarchy; }
    TerritorialHierarchy& getHierarchy() { return hierarchy; }

    // 3 level
    bool findRegion(const std::string& name, TerritorialUnit*& out);
    bool findDistrict(const std::string& name, TerritorialUnit*& out);
    bool findTown(const std::string& name, TerritorialUnit*& out);
};