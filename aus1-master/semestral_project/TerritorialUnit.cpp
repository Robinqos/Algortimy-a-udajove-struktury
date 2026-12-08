#include "TerritorialUnit.hpp"

TerritorialUnit::TerritorialUnit(Type t, const std::string& n)
    : type(t), name(n), townCode(0), countyCode(0), regionCode(0), townPtr(nullptr) {}

TerritorialUnit::TerritorialUnit(const std::string& name, size_t townCode, size_t countyCode, size_t regionCode)
    : type(TOWN), name(name), townCode(townCode), countyCode(countyCode), 
      regionCode(regionCode), townPtr(nullptr) {}

const std::string& TerritorialUnit::getName() const {
    return name;
}

void TerritorialUnit::addDistrict(const District& district) {
    districts.push_back(district);
}