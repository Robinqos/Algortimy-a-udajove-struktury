#include "District.hpp"
#include "TerritorialUnit.hpp"

District::District(TerritorialUnit* town, size_t numOfDistrict, size_t partyCount)
    : town(town), numOfDistrict(numOfDistrict), results(partyCount + 1, 0) {}