#pragma once
#include <cstddef>
#include <vector>
//#include "TerritorialUnit.hpp"     

class TerritorialUnit;

/**
 * @brief Trieda reprezentujuca jeden volebny okrsok.
 * 
 * Kazda obec moze mat viacero okrskov. Okrsok uchovava
 * vysledky hlasovania pre jednotlive politicke strany.
 */
class District {
private:
    TerritorialUnit* town;          //ukazovatel na obec
    size_t numOfDistrict;
    std::vector<size_t> results;    //cislo strany -> hodnota

public:
    /**
     * @brief Konstruktor okrsku.
     * @param town Ukazovatel na nadradenu obec
     * @param numOfDistrict Cislo okrsku
     * @param partyCount Celkovy pocet politickych stran (potrebne pre alokaciu vektora)
     */
    District(TerritorialUnit* town, size_t numOfDistrict, size_t partyCount);
    
    TerritorialUnit* getTown() const { return town; }
    size_t getDistrictNumber() const { return numOfDistrict; }
    const std::vector<size_t>& getResults() const { return results; }
    std::vector<size_t>& getResults() { return results; }   
    
    void setResult(size_t partyIndex, size_t votes) { results[partyIndex] = votes; }
};