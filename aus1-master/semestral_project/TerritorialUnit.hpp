#pragma once
#include <string>
#include <vector>
#include <cstddef>
#include "District.hpp"

/**
 * @brief Trieda reprezentujuca jednu uzemnu jednotku.
 * 
 * Moze predstavovat obec, okres, kraj alebo celu Cesku republiku.
 * Pre obce (TOWN) obsahuje zoznam okrskov (District).
 * Pre vsetky typy obsahuje kumulativne vysledky hlasovania.
 * Pouziva pointer townPtr na odkazovanie sa na povodne nacitane data obce.
 */
class TerritorialUnit {
public:
    enum Type { COUNTRY, REGION, DISTRICT, TOWN };
    
private:
    Type type;
    std::string name;
    // okrsky - len pre TOWN
    size_t townCode;        
    size_t countyCode;      
    size_t regionCode;      
    std::vector<District> districts;  
    
    // Pre vssetky
    std::vector<size_t> cumulativeResults;
    
    // Pre TOWN
    TerritorialUnit* townPtr;

public:
    TerritorialUnit() : type(COUNTRY), townCode(0), countyCode(0), regionCode(0), townPtr(nullptr) {}       //prazdna jednotka typu COUNTRY

    // pre COUNTRY, REGION, DISTRICT
    TerritorialUnit(Type t, const std::string& n);
    
    // pre TOWN
    TerritorialUnit(const std::string& name, size_t townCode, size_t countyCode, size_t regionCode);

    // na porovnanie 2 TU.
    bool operator==(const TerritorialUnit& other) const {
        if (type != other.type) return false;
        if (name != other.name) return false;
        if (type == TOWN) {
            return townCode == other.townCode;
        }
        return true;
    }
    
    bool operator!=(const TerritorialUnit& other) const {
        return !(*this == other);
    }

    // Gettery
    Type getType() const { return type; }
    const std::string& getName() const;
    size_t getTownCode() const { return townCode; }
    size_t getCountyCode() const { return countyCode; }
    size_t getRegionCode() const { return regionCode; }
    
    //kumulativne vysledky(vrati odkaz)
    std::vector<size_t>& getCumulativeResults() { return cumulativeResults; }
    const std::vector<size_t>& getCumulativeResults() const { return cumulativeResults; }               //vypis
    void initCumulativeResults(size_t partyCount) { cumulativeResults.assign(partyCount + 1, 0); }      //init na 0, pre pocet stran
    
    // Pre TOWN
    const std::vector<District>& getDistricts() const { return districts; }                             //vypis
    std::vector<District>& getDistricts() { return districts; }  
    void addDistrict(const District& district);
    TerritorialUnit* getTownPtr() const { return townPtr; }                                             //vrati ukazovatel na povodnu obec (pre pristup k jej okrskom)
    void setTownPtr(TerritorialUnit* ptr) { townPtr = ptr; }                                            //Nastavi ukazovatel na povodnu obec
    
    // Pre vsetky
    void setName(const std::string& n) { name = n; }
};